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



char
YX11_gather_visual      (void)
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   long        x_winid     =    0;
   char        x_desk, x_type, x_focus, x_size, x_locn, x_scrn;
   char        x_title     [LEN_FULL]  = "";
   short       x_left, x_topp, x_wide, x_tall;
   int         n           =    0;
   /*---(header)-------------------------*/
   DEBUG_FILE   yLOG_enter   (__FUNCTION__);
   /*---(update data)--------------------*/
   rc = yX11_reset ();
   /*---(walk windows)-------------------*/
   rc = yX11_win_by_cursor (YDLST_HEAD, &x_winid, NULL, x_title, &x_focus, &x_type, &x_desk, &x_left, &x_topp, &x_scrn, &x_locn, &x_wide, &x_tall, &x_size, NULL);
   DEBUG_FILE   yLOG_value   ("cursor"    , rc);
   while (rc >= 0) {
      /*> printf ("  %1d  %-100.100s  %c %c  %4d %4d %c %c %4d %4d %c\n", x_desk, x_title, x_type, x_focus, x_left, x_topp, x_scrn, x_locn, x_wide, x_tall, x_size);   <*/
      n = RUN_by_winid (x_winid, NULL, NULL, NULL, NULL);
      DEBUG_FILE   yLOG_value   ("x_winid"   , x_winid);
      if (n >= 0) {
         rc = RUN_add_yx11 (x_winid, x_desk, x_left, x_topp, x_scrn, x_locn, x_wide, x_tall, x_size, x_title);
         DEBUG_FILE   yLOG_value   ("RUN_add"   , rc);
      }
      rc = yX11_win_by_cursor (YDLST_NEXT, &x_winid, NULL, x_title, &x_focus, &x_type, &x_desk, &x_left, &x_topp, &x_scrn, &x_locn, &x_wide, &x_tall, &x_size, NULL);
      DEBUG_FILE   yLOG_value   ("cursor"    , rc);
   }
   /*---(complete)-----------------------*/
   DEBUG_FILE   yLOG_exit    (__FUNCTION__);
   return 0;
}



static void      o___END_OF_CODE_____________o (void) {;}
