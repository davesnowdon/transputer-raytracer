/* 
        Image loader for Raytracing program with pattern mapping 
        By G Churchouse 1990
*/

/* includes */

#include <stdio.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <otadpole.h>
#include <pixrect/pixrect_hs.h>

/* communication macros */

#define topstatus( ) ((link_adaptor_p[TADPOLE_OSREG_OFFSET]) & 0xff)
#define tipstatus( ) ((link_adaptor_p[TADPOLE_ISREG_OFFSET]) & 0xff)
#define tputc( ch )  ((link_adaptor_p[TADPOLE_ODREG_OFFSET]) = ch )
#define tgetc( )     ((link_adaptor_p[TADPOLE_IDREG_OFFSET]) & 0xff)

/* constants common to C and occam code */

#define IMAGE_LOADED    1
#define IMAGE_CLEAR     2
#define max_image_size  524288 

char    *link_adaptor_p;                /* link pointer */
int     tadpole_descriptor;             /* tadpole type */

/* set up tadpole-Sun communication */

void    open_tadpole_with_shared_mem( sh_mem_addr )
char    **sh_mem_addr;
{
        int     len, prot, share, offset;
        char    *addr, *paddr, *valloc();

        /* open tadpole device */
        tadpole_descriptor = open( "/dev/vme24d32", O_RDWR | O_EXCL );

        if ( tadpole_descriptor == -1 )
        {       
                perror("Bad Tadpole Open");
                exit(1);
        }
        
        /* map the link adaptor */
        offset = 0x9fe000;
        len = getpagesize();
        prot = PROT_READ | PROT_WRITE ;
        share = MAP_SHARED;
        addr = ( char *) 0;
        if (( link_adaptor_p = mmap( addr, len, prot, share, 
                             tadpole_descriptor, offset))== ( char * ) -1 ) 
        {
                perror(" Link adaptor memory map failed ");
                exit(1);
        }
        
        /* map the shared store */
        offset = 0x840000;
        len = getpagesize() * 192;
        prot = PROT_READ | PROT_WRITE ;
        share = MAP_SHARED;
        addr = ( char *) 0;
        if (((*sh_mem_addr) = mmap( addr, len, prot, share,
                             tadpole_descriptor, offset )) == (char * ) -1)
        {       
                perror(" Shared memory mmap failed");
                exit(1);
        }
        
}

/* get character from tadpole */

char    get_char()
{
        for(; !(tipstatus() & TADPOLE_DATA_READYM ); );
        return( tgetc() );
}

/* send character to tadpole */

void    put_char(c)
char    c;
{
        for(; !(topstatus() & TADPOLE_OP_READYM ); );
        tputc(c);
}

/* shut down tadpole-Sun communication */

void    close_tadpole()
{
        if ( close(tadpole_descriptor) == -1 )
        {
                perror(" Bad Tadpole Close ");
                exit(1);
        }
}

/* send 32 bit integer to tadpole */

void    put_int(i)
int     i;
{       
        put_char((char) ((i >> 24) & 0xff));
        put_char((char) ((i >> 16) & 0xff));
        put_char((char) ((i >> 8) & 0xff));
        put_char((char) (i & 0xff));
}

/* load image file into shared store */

void    im_load( name, shared_addr )
char    *name;
char    *shared_addr;
{
        struct  rasterfile  header;
        char    colourmap[3*256];
        FILE    *pic_file;
        int     map_length, image_length;
        int     height, width, depth, rastype , maptype; 
        int     index;
        
        /* open file */
        
        pic_file = fopen(name,"r");
        if ( pic_file==NULL )
        {       
                perror("Unable to Open file");
                exit(1);
        }

        /* read header */
        (void) fread(&header, sizeof( struct rasterfile), 1, pic_file);

        /* check header */

        if ( header.ras_magic != RAS_MAGIC )
        {
                perror(" File does not have correct magic number for a rasterfile ");
                exit(1);
        }     

        height  = header.ras_height;
        printf(" Height       = %d\n",height);
        width   = header.ras_width;
        printf(" Width        = %d\n",width);
        rastype = header.ras_type;
        printf(" Type         = %d =",rastype);
        switch ( rastype )
        {
                case RT_OLD: printf(" old format \n");
                        break;
                case RT_STANDARD: printf(" standard format \n");
                        break;
                case RT_BYTE_ENCODED: printf(" byte encoded format\n");
                        break;
                case RT_EXPERIMENTAL: printf(" experimental format\n");
                        break;
                default:printf(" Unknown format ");
                        break;
        }
        maptype = header.ras_maptype;
        printf(" Map type     = %d =",maptype);
        switch ( maptype )
        {
                case RMT_RAW: printf(" raw format \n");
                        break;
                case RMT_NONE: printf(" no colourmap \n");
                        break;
                case RT_EQUAL_RGB: printf(" equal RGB format\n");
                        break;
                default:printf(" Unknown  map type \n");
                        break;
        }
        depth   = header.ras_depth;
        printf(" Depth        = %d = ",depth); 
        switch ( depth )
        {
                case 1: printf(" monochrome \n");
                        break;
                case 8: printf(" 8 bit colour \n");
                        break;
                default:printf(" Unknown  \n");
                        break;
        }
        map_length = header.ras_maplength;
        printf(" Map length   = %d \n",map_length);
        image_length = header.ras_length ;
        printf(" Image length = %d \n\n", image_length);

        /* if map missing set depth to 1 */

        if ( map_length == 0 )
                depth = 1;

        /* deal with old image headers where image length not set */

        if ( rastype == RT_OLD )
                image_length = ( height * width * depth) /8; 

        /*  is image too large for current settings */

        if ( image_length > max_image_size )
        {
                perror(" Image too large ");
                exit(1);
        }                        

        /* get colourmap */
        
        switch ( depth )
        {
                case 8: (void) fread(colourmap, 1, map_length, pic_file);
                        break;
                case 1: (void) fseek(pic_file, map_length, 1 );
                        break;
                default:perror(" Unknown colour map depth ");
                        exit(1);
                        break;
        }
 
        /* unsupported colour maps */

        if ( maptype == RMT_RAW )
        {
                perror(" Rasterfile has unsupported RAW colour data ");
                exit(1);        
        }                        

        if (( maptype != RMT_NONE ) && ( maptype != RMT_EQUAL_RGB ))
        { 
                perror(" Rasterfile has invalid colour map ");
                exit(1);
        }

        /* unsupported image types */
        
        if ( rastype == RT_BYTE_ENCODED )
        {
                perror(" Rasterfile is byte encoded - please uncompress");
                exit(1);
        }

        if (( rastype != RT_OLD ) && ( rastype != RT_STANDARD ))
        {
                perror(" Rasterfile has invalid image type ");
                exit(1);
        }
        
        /* read image */
        
        (void) fread(shared_addr, 1, image_length, pic_file);

        /* close the file */
        (void) fclose(pic_file);

        /* inform tadpole */
        put_char(IMAGE_LOADED);

        /* send image info */
        put_int(height);
        put_int(width);
        put_int(depth);
        put_int(image_length);
        put_int(map_length);

        /* send colour map */

        if ( map_length > 0 )
                for ( index =0 ; index < map_length ; index ++ )
                        put_char( colourmap[index] );
 

        /* wait for acknowledgement */
        get_char();
}
 
/**********************************************************************/

/* main program */

void    main(argc,argv)
int     argc;
char    **argv;
{

        char    *tadpole_mem;   /* pointer to shared memory */
        int index;              /* current filename index */
        int image_files;        /* number of images to be loaded */
        int first_file;         /* index of first file name to be accessed */
        
        image_files = argc;
        first_file = 1;

        printf(" Tadpole Image Loader v1.2   ( G Churchouse 1990 ) \n\n" );                 

        open_tadpole_with_shared_mem( &tadpole_mem );
        
        /* check if image store is to be cleared */
        
        if (( image_files >1 ) && ( *argv[1] == '-' ))
        {
                put_char(IMAGE_CLEAR);
                first_file = 2;                 /* skip - flag */
                printf( " Rack image store cleared \n\n" );
        }         

        /* check if any files are to be loaded */
                
        if ( image_files < 2 )
        {
                perror(" No image files specified for loading");
                exit(1);
        }
        
        /* load the images */

        for ( index = first_file ; index < image_files ; index++)
        {
                printf(" ----> Loading '%s' \n", argv[index] ); 
                im_load( argv[index], tadpole_mem );
                printf(" ----> Done \n\n");
        }
        
        close_tadpole();
}
       
           
