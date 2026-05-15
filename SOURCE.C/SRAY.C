
#include <stdio.h>
#include <pixrect/pixrect_hs.h>
#include <sys/file.h> 
#include <sys/mman.h>
#include <sys/types.h>
#include <otadpole.h>

/***********************************************************************/
#define BLOCKS_PER_SIDE  28
#define BLOCK_SIZE       32

#define OFFSET_X          126
#define OFFSET_Y          0
/***********************************************************************/

#define NUM_BLOCKS (BLOCKS_PER_SIDE * BLOCKS_PER_SIDE)
#define MAX_PROCS  64

struct pixrect *cg;
int tadpole;
char *tadpolep;
int topen(),close(),tipstatus(),topstatus(),tputc(),tgetc();

main(argc, argv)
{
  topen();
  pix_open ();
  
  fill_colourmap(cg);
  write_screen (cg, argc, argv );
  
  pr_close(cg); 
  tclose();
  exit(0);
}

  pix_open ()
{
  if ((cg = pr_open("/dev/fb"))==NULL)
    { 
      perror("Color screen"); exit(1);
    }
}

fill_colourmap (cg)

     struct pixrect *cg;

{
  int i;
  unsigned char red[256], green[256], blue[256];
  

  for (i= 0; i < 248; i++)
    {
      red[i]   = (i % 8) * 36;
      green[i] = ((i / 8) % 8) * 42;
      blue[i]  = (i / 64) * 84;
    }

  pr_putcolormap(cg, 0, 248, red, green, blue);

}
  /************************ TADPOLE VME PROCS ****************************/
  
  topen()
{
  int prot,share,offset,pagesize;
  unsigned len;
  char *addr,*paddr;
  
  tadpole = open("/dev/vme24d32",O_RDWR | O_EXCL);
  if (tadpole == -1) {
    fprintf(stderr,"open returned error");
    perror("tadpole0");
    exit(1);
  }
  pagesize = getpagesize();
  len = pagesize;
  addr = (char *) 0; 
  
  prot = PROT_READ | PROT_WRITE;
  share = MAP_SHARED;
  offset = 0x9fe000;
  fflush(stderr);
  if ((paddr = mmap(addr,len,prot,share,tadpole,offset)) == (char *) -1)
    {
    fprintf(stderr,"mmap failed");
    perror("tadpole0");
    exit(1);
  }
  tadpolep = (char *)paddr;
  return 0;
}
  
  tclose ()
{
  if (close(tadpole) == -1)
    {
    fprintf(stderr,"close returned error");
    perror("tadpole0");
    exit(1);
  }
  return (0);
}
  
  tipstatus()
{
  char status;
  status = tadpolep[TADPOLE_ISREG_OFFSET];
  return status & 0xff;
}
  
  topstatus()
{
  char status;
  status = tadpolep[TADPOLE_OSREG_OFFSET];
  return status & 0xff;
}
  /******************************************************************/
  
  tgetc()
{
  unsigned char c;
  c = tadpolep[TADPOLE_IDREG_OFFSET];
  return c & 0xff;
}
  tputc(ch)
unsigned ch;
{
  tadpolep[TADPOLE_ODREG_OFFSET] = ch;
  return 0;
}
  /******************************** end tadpole procs ******************/
  
  get_char()

{
  unsigned char c;
  
  for (;!(tipstatus() & TADPOLE_DATA_READYM); );
  c = tgetc();
  return(c);
}
  
  put_char (c)
     unsigned char c;
     
{
  for (;!(topstatus() & TADPOLE_OP_READYM););
  tputc(c);
}
  
  /*************************************************************/
  write_screen (cg, argc, argv)

  struct pixrect *cg;
  int argc;
  char *argv[];

{
  char chr, ans;
  FILE *fopen(), *fp;
  struct pixrect *pix_block;
  struct mpr_data *pix_block_data;
  int sync, x, y, n, x_origin, y_origin, pipe_length, model;
  char ch, *pixp;
  unsigned char any;

  for (;!(topstatus() & TADPOLE_OP_READYM);)
    {
      printf ("Not ready\n");
    }
  
  
  if ((pix_block=mem_create (BLOCK_SIZE, BLOCK_SIZE, 8)) == NULL)
    {
      printf ("failed to open block buffer\n");
      exit(1);
    }
  else
    {
      pix_block_data = mpr_d(pix_block);
    }
  pr_rop(cg, 0, 0, 1152, 900, (PIX_SRC | PIX_COLOR(0)), NULL, 0, 0);

  /* ========  User interface code goes in here  ================== */
  
  pipe_length = 64;

  /* ============================================================== */

  put_char (127);                /*   send start signal to rack     */
  any = get_char();              /*   receive ACK                   */

  put_char (pipe_length);        /*   send pipe length              */
  put_char (BLOCK_SIZE);         /*   send patch size               */

  /* ============================================================== */

  /*  send world data from file      */

  if (argc != 2)
    {
     printf("error, invalid file arguments\n");
     printf("%d",argc);
    }
  else
    {

     if ( (fp = fopen(*++argv, "r")) == NULL )
       {
        printf("error, can't open %s\n", *argv);
       }
     else
       {

        chr=getc(fp);
        ans=get_char(); 
  
        while (( chr != EOF ) && ( ans !='F' ))
          { 
           if ( chr == '*' )  /* comment line found in file */
             {
              chr=getc(fp);
              while ( chr !='*' )
                {
                 chr=getc(fp);
                }
              chr=getc(fp);
              chr=getc(fp);
             }
           else              /* description line found in file */
             {
              while (( chr != ':' ) && ( chr !='E'))
              /* read up to attributes */
                {
                 put_char(chr);
                 chr=getc(fp);
                }
              if ( chr != 'E' )
		{
                 chr = ','; 
                 put_char(chr);
                }
              else
                {
                 put_char(chr);
                 chr=getc(fp);
                 put_char(chr);
                }

              while ( chr != '!' )
              /* read rest of line */
                {
                 while ((( chr < '0' ) || ( chr > '9' )) && ( chr != '-' ))
                 /* remove comm before '=' */
	           chr=getc(fp);

		 while (( chr != ',' ) && ( chr !='!' ))
                 /* output floating point */
                   { 
                    put_char(chr);
                    chr=getc(fp);
                   }
                 put_char(chr);
                }
              ans=get_char();
              chr=getc(fp);
              chr=getc(fp);
             }
           }

        if ( ans != 'T' )
          {
           put_char(chr);
           ans=get_char();
           printf("error, at object %d",ans);
           ans=get_char();
           printf(", operand %d\n",ans);
          }
        fclose(fp);
       }
     }


   /* ============================================================== */
   if ( ans== 'T' )
     {
     for (n=0 ; n< NUM_BLOCKS ; n++ )
       {
        x = get_char();
        y = get_char();
        x_origin = (x*BLOCK_SIZE) + OFFSET_X;
        y_origin = (((BLOCKS_PER_SIDE - 1) - y) * BLOCK_SIZE) + OFFSET_Y;
        pix_block_data->md_image = (short *) tadpolep;
        pr_rop (cg,x_origin,y_origin,BLOCK_SIZE, BLOCK_SIZE,PIX_SRC,pix_block,0,0);  
        sync = get_char();   /* tell tadpole all data is read */
       }
     }
 }
