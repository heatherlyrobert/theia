/*============================[[    beg-code    ]]============================*/
/*········´ ´·············headers·´ ´·········································*/
#include    "theia.h"
/*········´ ´·····················´ ´·········································*/



/*===[[ BEG GNU GENERAL PUBLIC LICENSE (GPL) WARNING ]]=======================*/
/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */

#define  P_COPYRIGHT   \
   "copyright (c) 2014 robert.s.heatherly at balsashrike at gmail dot com"

#define  P_LICENSE     \
   "the only place you could have gotten this code is my github, my website,¦"   \
   "or illegal sharing. given that, you should be aware that this is GPL licensed."

#define  P_COPYLEFT    \
   "the GPL COPYLEFT REQUIREMENT means any modifications or derivative works¦"   \
   "must be released under the same GPL license, i.e, must be free and open."

#define  P_INCLUDE     \
   "the GPL DOCUMENTATION REQUIREMENT means that you must include the original¦" \
   "copyright notice and the full licence text with any resulting anything."

#define  P_AS_IS       \
   "the GPL NO WARRANTY CLAUSE means the software is provided without any¦"      \
   "warranty and the author cannot be held liable for damages."

#define  P_THEFT    \
   "if you knowingly violate the spirit of these ideas, i suspect you might¦"    \
   "find any number of freedom-minded hackers may take it quite personally ;)"

/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */
/*===[[ END GNU GENERAL PUBLIC LICENSE (GPL) WARNING ]]=======================*/



char         /*--> read all schemes from source file -----[ ------ [ ------ ]-*/
CONF_read               (char a_real)
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_file      [LEN_HUND]  = "";
   FILE       *f           = NULL;          /* file handle for source file    */
   char        x_recd      [LEN_RECD];
   int         x_len       =    0;
   int         x_read      =    0;
   int         x_accept    =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(set file)-----------------------*/
   DEBUG_PROG   yLOG_char    ("a_real"    , a_real);
   if (a_real == 'y')  strcpy (x_file, THEIA_CONFIG);
   else                strcpy (x_file, THEIA_UCONFIG);
   DEBUG_PROG   yLOG_info    ("x_file"    , x_file);
   /*---(open file)----------------------*/
   rc = yENV_open (x_file, "", 'r', &f);
   DEBUG_PROG   yLOG_value   ("open"      , rc);
   --rce;  if (rc < 0 || f == NULL) {
      yURG_err (YURG_FATAL, "config file could not be openned");
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read schemes)-------------------*/
   while (1) {
      /*---(read record)--------------------*/
      rc = yENV_read (f, '-', '-', '-', 'y', &x_read, &x_accept, x_recd, NULL, &x_len);
      DEBUG_PROG   yLOG_value   ("read"      , rc);
      if (rc <  0) {
         DEBUG_PROG   yLOG_note    ("trouble reading");
         rc = yENV_close (&f);
         DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      if (rc == RC_DONE) {
         DEBUG_PROG   yLOG_note    ("already at end-of-file");
         break;
      }
      /*> DEBUG_PROG   yLOG_complex ("x_recd"    , "%3då%sæ", x_len, x_recd);         <*/
      /*---(address themes)--------------*/
      if (strncmp (x_recd, "foreground ", 11) == 0) {
         DEBUG_PROG   yLOG_note    ("identified a foreground entry");
         rc = FORE_handler (x_recd);
         DEBUG_PROG   yLOG_value   ("handler"   , rc);
      }
      /*---(address backgrounds)---------*/
      else if (strncmp (x_recd, "background ", 11) == 0) {
         DEBUG_PROG   yLOG_note    ("identified a background entry");
         rc = BACK_handler (x_recd);
         DEBUG_PROG   yLOG_value   ("handler"   , rc);
      }
   }
   /*---(close file)---------------------*/
   rc = yENV_close (&f);
   DEBUG_PROG   yLOG_value   ("close"     , rc);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return 0;
}



static void      o___END_OF_CODE_____________o (void) {;}
/*============================[[    en-code    ]]============================*/
