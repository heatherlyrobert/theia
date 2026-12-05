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
main               (int a_argc, char *a_argv [])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         = -10;           /* return code for errors         */
   char        rc          =   0;           /* generic return code            */
   char        n           =   0;
   /*---(preprare)-----------------------*/
   rc = PROG_urgents (a_argc, a_argv );
   DEBUG_PROG   yLOG_value   ("urgents"   , rc);
   --rce;  if (rc <  0) {
      PROG_shutdown  ();
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   rc = PROG_startup (a_argc, a_argv );
   DEBUG_PROG   yLOG_value   ("startup"   , rc);
   --rce;  if (rc <  0) {
      PROG_shutdown  ();
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   if (rc == 1) {
      PROG_shutdown  ();
      DEBUG_PROG   yLOG_exit    (__FUNCTION__);
      return 1;
   }
   /*---(pre-run)------------------------*/
   rc = PROG_dawn    ();
   DEBUG_PROG   yLOG_value    ("dawn"      , rc);
   --rce;  if (rc <  0) {
      PROG_shutdown  ();
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(catch up fifo)------------------*/
   /*> rc = FIFO_listen (FILE_FIFO);                                                  <*/
   /*> rc = FIFO_eater (FILE_FIFO);                                                   <*/
   /*> rc = FIFO_eater ("/tmp/xprop.txt");                                            <*/
   DEBUG_PROG   yLOG_value    ("listen"    , rc);
   /*---(run)----------------------------*/
   if (my.eterm > 0)  {
      if (strcmp (my.back_req, "·") != 0) {
         BACK_set (my.back_req);
      }
   }
   if (strcmp (my.fore_req, "·") != 0) {
      FORE_set (my.fore_req);
   }
   DEBUG_PROG   yLOG_char     ("report"    , my.report);
   switch (my.report) {
   case  '·' : break;
   case  '!' : REPORT_quarter (my.fore_act);      break;
   case  'p' : PAGE_single ();                    break;
   case  'P' : PAGE_multi  ();                    break;
   case  'b' : BACK_report (stdout);              break;
   }
   if (strcmp (my.shortcut, "") != 0) {
      DEBUG_PROG   yLOG_note     ("running a goto");
      DEBUG_PROG   yLOG_info     ("shortcut"  , my.shortcut);
      n = RUN_by_terse (my.shortcut);
      DEBUG_PROG   yLOG_value    ("n"         , n);
      if (n >= 0) {
         DEBUG_PROG   yLOG_value    ("r_winid"   , g_runs [n].r_winid);
         rc = yX11_win_goto (g_runs [n].r_winid);
         DEBUG_PROG   yLOG_value    ("goto"       , rc);
      }
   }
   /*---(post_run)-----------------------*/
   rc = PROG_dusk    ();
   DEBUG_PROG   yLOG_value    ("dusk"      , rc);
   /*---(wrapup)-------------------------*/
   rc = PROG_shutdown  ();
   DEBUG_PROG   yLOG_value    ("shutdown"  , rc);
   /*---(complete)-----------------------*/
   return rc;
}


char
main_OLD           (int a_argc, char *a_argv [])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         = -10;           /* return code for errors         */
   char        rc          =   0;           /* generic return code            */
   int         x_log       =   0;           /* logger id                      */
   int         x_ppid      =   0;
   char        x_back      =   '-';
   char        x_theme     [ 5]   = "00";
   int         i           =   0;
   int         j           =   0;
   char        t           [LEN_HUND]  = "";
   /*---(preprare)-----------------------*/
   rc = PROG_urgents (a_argc, a_argv );
   DEBUG_PROG   yLOG_value   ("urgents"   , rc);
   --rce;  if (rc <  0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   rc = PROG_startup (a_argc, a_argv );
   DEBUG_PROG   yLOG_value   ("startup"   , rc);
   --rce;  if (rc <  0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(find eterm or hestia)-----------*/
   DEBUG_PROG   yLOG_note    ("before runtime_read");
   rc = RUNTIME_read  ();
   DEBUG_PROG   yLOG_value   ("read"      , rc);
   /*> --rce;  if (rc < 0) {                                                          <* 
    *>    DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);                              <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <*/
   /*> printf ("before TERM_find\n");                                              <*/
   rc = TERM_find (getppid(), &x_ppid);
   DEBUG_PROG   yLOG_value   ("term_find" , rc);
   --rce;  if (rc < 0)                 return rce;
   /*> for (i = 0; i < g_nrun; ++i) {                                                 <* 
    *>    if (x_ppid != g_runs [i].ppid)  continue;                                   <* 
    *>    x_back =  g_runs[i].back_key;                                               <* 
    *>    strcpy (x_theme, g_runs [i].theme_ref);                                     <* 
    *>    break;                                                                      <* 
    *> }                                                                              <*/
   /*> printf ("before SCHEMES_read\n");                                           <*/
   /*---(get schemes)--------------------*/
   rc = CONF_read (FILE_SCHEMES);
   DEBUG_PROG   yLOG_value   ("schemes"   , rc);
   /*> if (strcmp ("00", my.fore) != 0)     THEME_find   (my.fore);                   <*/
   /*> if (strchr ("*-", my.back) == NULL)  BACK_find    (my.back);               <*/
   /*---(set environment)----------------*/
   if (my.report == 'x' && G_cback   >  0)  {
      printf ("export theia_tint=\"%2.2s § %-6.6s § %-12.12s § %-7.7s § %9d §\";\n",
            G_backs [G_cback].b_abbr, G_backs [G_cback].b_terse, G_backs [G_cback].b_name,
            G_backs [G_cback].b_hex , G_backs [G_cback].b_value);
      /*> printf ("export theia_1_abbr=%c;\n" , G_backs [G_cback].key);                  <* 
       *> printf ("export theia_2_color=%s\n", G_backs [G_cback].color);                 <* 
       *> printf ("export theia_3_hex=%06x;\n", G_backs [G_cback].b_hex);                  <*/
   }
   if (my.report == 'x' && my.theme  > 0)  {
      printf ("export theia_text=\"%c § %-2.2s § %-16.16s §\";\n",
            G_fores [my.theme].f_style, G_fores [my.theme].f_abbr , G_fores [my.theme].f_name);
      /*> printf ("export theia_5_ref=%s;¦"  , G_fores [my.theme].f_abbr);              <* 
       *> printf ("export theia_6_name=%s;¦" , G_fores [my.theme].f_name);               <* 
       *> printf ("export theia_7_style=%c;¦", G_fores [my.theme].f_style);              <*/
   }
   if (my.report == 'x')  return 0;
   /*---(set back)-----------------------*/
   /*> if (my.back_req == '*') {                                                                <* 
    *>    for (i = 1; i < G_nback; ++i) {                                                       <* 
    *>       /+> BACK_find    (G_backs [i]);                                              <+/   <* 
    *>       /+> BACK_set      ();                                                        <+/   <* 
    *>       printf ("%c  %s\n", G_backs [i].abbr, G_backs [i].name);                           <* 
    *>       usleep (750000);                                                                   <* 
    *>    }                                                                                     <* 
    *>    return 0;                                                                             <* 
    *> }                                                                                        <*/
   if (G_cback   >  0)  {
      /*> BACK_set      ();                                                           <*/
      RUNTIME_write ();
   }
   if (my.custom >= 0)  {
      BACK_custom   ();
      RUNTIME_write ();
   }
   /*---(set theme)----------------------*/
   if (my.theme  > 0)  {
      THEME_set     ();
      RUNTIME_write ();
   }
   /*---(display)------------------------*/
   /*> if (strcmp ("00", my.fore) == 0)   THEME_find   (x_theme);                     <*/
   /*> if (my.back == '-')                BACK_find    (x_back);                    <*/
   if      (my.report == 'w')  REPORT_wide    (my.theme );
   else if (my.report == 'e')  REPORT_every   (my.theme );
   else if (my.report == 'f')  REPORT_fullsome(my.theme );
   else if (my.report == 'n')  REPORT_narrow  (my.theme );
   else if (my.report == '!')  REPORT_quarter (my.theme );
   else if (my.report == 't')  REPORT_tiny    (my.theme );
   /*> else if (my.report == 'b')  BACK_report    ();                                 <+/   <*/
   else if (my.report == 'r')  RUNTIME_report ();
   /*---(complete)-----------------------*/
   DEBUG_PROG  yLOG_exit    (__FUNCTION__);
   yLOGS_end     ();
   return 0;
}
