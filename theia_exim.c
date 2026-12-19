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



/*====================------------------------------------====================*/
/*===----                      export/import                           ----===*/
/*====================------------------------------------====================*/
static void      o___EXIM____________________o (void) {;}

char
EXIM__handler           (char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_recd      [LEN_RECD]  = "";
   char        x_field     [LEN_HUND]  = "";
   char       *p           = NULL;
   char       *q           = "§";
   int         l           =    0;
   int         c           =    0;
   int         n           =    0;
   double      v           =  0.0;
   char        x_hint      [LEN_SHORT] = "";
   long        x_winid     =    0;
   char        x_hex       [LEN_LABEL] = "";
   char        x_back      [LEN_TERSE] = "";
   char        x_fore      [LEN_TERSE] = "";
   int         x_eterm     =    0;
   int         x_use       =    0;
   char        x_desk      =    0;
   char        x_exist     =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_CONF   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   DEBUG_CONF   yLOG_info    ("a_recd"    , a_recd);
   /*---(prepare)---------------------*/
   ystrlcpy (x_recd, a_recd, LEN_RECD);
   p = strtok (x_recd, q);
   DEBUG_CONF   yLOG_point   ("p"         , p);
   n = G_nrun;
   /*---(parse record)----------------*/
   --rce;  while (p != NULL) {
      ystrlcpy  (x_field, p, LEN_HUND);
      if (c != 2)  ystrldchg  (x_field, '·', ' ', LEN_HUND);
      ystrltrim (x_field, ySTR_BOTH, LEN_HUND);
      l = strlen (x_field);
      DEBUG_CONF   yLOG_complex ("parse"     , "%d, %2då%sæ", c, l, x_field);
      switch (c) {
      case  0 :  /*···· hint ··············*/
         ystrlcpy  (x_hint, x_field, LEN_SHORT);
         DEBUG_CONF   yLOG_info    ("x_hint"    , x_hint);
         break;
      case  1 :  /*···· window reference ··*/
         DEBUG_CONF   yLOG_note    ("window id value");
         yconv_2float (x_field, NULL, &v);
         x_winid = v;
         DEBUG_CONF   yLOG_value   ("x_winid"   , x_winid);
         break;
      case  2 :  /*···· window id hex ·····*/
         DEBUG_CONF   yLOG_note    ("hex value");
         ystrlcpy  (x_hex , x_field, LEN_LABEL);
         ystrldchg (x_hex , '0', '·', LEN_LABEL);
         if (x_hex [3] == '·')  x_hex [3] = '0';
         ystrldchg (x_field, '·', '0', LEN_LABEL);
         yconv_2hex (x_field, NULL, &v);
         DEBUG_CONF   yLOG_value   ("v"         , v);
         if (x_winid != v)  DEBUG_CONF   yLOG_note    ("winid and hex do not match");
         break;
      case  3 :  /*···· background ········*/
         if (strcmp (x_field, "´") != 0) {
            rc = BACK_by_terse (x_field, NULL, NULL, NULL, NULL, NULL);
            if (rc < 0) { rc = --rce; break; }
         }
         ystrlcpy  (x_back, x_field, LEN_TERSE);
         DEBUG_CONF   yLOG_info    ("x_back"    , x_back);
         break;
      case  4 :  /*···· foreground ········*/
         if (strcmp (x_field, "´") != 0) {
            rc = FORE_by_abbr (x_field, NULL, NULL, NULL, NULL, NULL, NULL);
            if (rc < 0) { rc = --rce; break; }
         }
         ystrlcpy  (x_fore, x_field, LEN_SHORT);
         DEBUG_CONF   yLOG_info    ("x_fore"    , x_fore);
         break;
      case  5 :  /*···· imported field ····*/
         break;
      case  6 :  /*···· verified field ····*/
         break;
      case  7 :  /*···· eterm rpid ········*/
         x_eterm = atoi (x_field);
         DEBUG_CONF   yLOG_value   ("x_eterm"   , x_eterm);
         break;
      }
      if (rc < 0)  break;
      ++c;
      if (c >= 8)  break;
      p = strtok (NULL, q);
      DEBUG_CONF   yLOG_point   ("p"         , p);
   }
   /*---(trouble)---------------------*/
   DEBUG_CONF   yLOG_value   ("c"         , c);
   DEBUG_CONF   yLOG_value   ("rc"        , rc);
   --rce;  if (c < 2 || rc < 0) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*---(check for exist/append)------*/
   /*> x_exist = RUN_by_winid (x_winid, NULL, NULL, NULL, NULL);                      <* 
    *> if (x_exist >= 0)  n = x_exist;                                                <*/
   /*---(save out)--------------------*/
   rc = RUN_add_from_exim (x_hint, x_winid, x_hex, x_back, x_fore, x_eterm);
   DEBUG_CONF   yLOG_value   ("add"       , rc);
   --rce;  if (rc < 0) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*> ystrlcpy  (G_runs [n].ru_hint, x_hint, LEN_SHORT);                             <* 
    *> DEBUG_CONF   yLOG_info    ("ru_hint"   , G_runs [n].ru_hint);                  <* 
    *> G_runs [n].ru_winid = x_winid;                                                 <* 
    *> DEBUG_CONF   yLOG_value   ("ru_winid"  , G_runs [n].ru_winid);                 <* 
    *> ystrlcpy  (G_runs [n].ru_hex , x_hex , LEN_LABEL);                             <* 
    *> DEBUG_CONF   yLOG_info    ("ru_hex"    , G_runs [n].ru_hex);                   <* 
    *> ystrlcpy  (G_runs [n].ru_back, x_back, LEN_TERSE);                             <* 
    *> DEBUG_CONF   yLOG_info    ("ru_back"   , G_runs [n].ru_back);                  <* 
    *> ystrlcpy  (G_runs [n].ru_fore, x_fore, LEN_TERSE);                             <* 
    *> DEBUG_CONF   yLOG_info    ("ru_fore"   , G_runs [n].ru_fore);                  <* 
    *> G_runs [n].ru_eterm = x_eterm;                                                 <* 
    *> DEBUG_CONF   yLOG_value   ("ru_eterm"  , G_runs [n].ru_eterm);                 <* 
    *> /+---(mark imported)---------------+/                                          <* 
    *> G_runs [n].ru_imported = '°';                                                  <* 
    *> /+---(advance)---------------------+/                                          <* 
    *> if (n == G_nrun)  ++G_nrun;                                                    <*/
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
EXIM_read               (char a_real)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_file      [LEN_HUND]  = "";
   FILE       *f           = NULL;
   char        x_recd      [LEN_RECD]  = "";
   int         x_len       =    0;
   int         x_read      =    0;
   int         x_accept    =    0;
   char        x_hint      [LEN_SHORT] = "";
   char        x_prev      [LEN_SHORT] = "";
   /*---(header)-------------------------*/
   DEBUG_FILE   yLOG_enter   (__FUNCTION__);
   DEBUG_FILE   yLOG_char    ("a_real"    , a_real);
   /*---(set output file)----------------*/
   if (a_real == 'y')   strcpy (x_file, THEIA_RUNTIME);
   else                 strcpy (x_file, THEIA_URUNTIME);
   DEBUG_FILE   yLOG_info    ("x_file"    , x_file);
   /*---(check file)---------------------*/
   rc = yENV_exists (x_file);
   DEBUG_PROG   yLOG_char    ("exists"    , rc);
   if (rc == '-') {
      DEBUG_PROG   yLOG_note    ("brand new run, no existing file");
      DEBUG_FILE   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   --rce;  if (rc != 'r') {
      DEBUG_PROG   yLOG_note    ("illegal type of file");
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(open file)----------------------*/
   rc = yENV_open (x_file, "", 'r', &f);
   DEBUG_PROG   yLOG_value   ("open"      , rc);
   --rce;  if (rc < 0 || f == NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read terminal)------------------*/
   --rce;  while (1) {
      /*---(read record)--------------------*/
      rc = yENV_read (f, '-', 'y', '-', 'y', &x_read, &x_accept, x_recd, NULL, &x_len);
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
      /*---(look for hind max)-----------*/
      if (x_recd [0] == '#') {
         /*   #ñ critical·´··åmax=ap,prv=--æ   */
         if (x_recd [1] != 'ñ')  continue;
         sprintf (x_hint, "%-2.2s", x_recd + 20);
         RUN_max_hint_set (x_hint);
         sprintf (x_prev, "%-2.2s", x_recd + 27);
         RUN_prev_set     (x_prev);
         continue;
      }
      /*---(handle the record)-----------*/
      /*> DEBUG_PROG   yLOG_note    ("calling handler");                              <*/
      rc = EXIM__handler (x_recd);
      /*---(done)------------------------*/
   }
   /*---(close file)---------------------*/
   rc = yENV_close (&f);
   DEBUG_PROG   yLOG_value   ("close"     , rc);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_FILE   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
EXIM_write               (char a_real)
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_file      [LEN_HUND]  = "";
   FILE       *f           = NULL;
   int         i           =    0;
   int         c           =    0;
   char        x_hint      [LEN_SHORT] = "";
   char        x_host      [LEN_HUND]  = "";
   char        x_heart     [LEN_HUND]  = "";
   char       *x_title     = "inventory of current eterm run-time data";
   char        x_labels    [LEN_HALF]  = "";
   char        x_sizing    [LEN_HALF]  = "";
   char        x_context   [LEN_LABEL] = "";
   /*---(header)-------------------------*/
   DEBUG_FILE   yLOG_enter   (__FUNCTION__);
   DEBUG_FILE   yLOG_char    ("a_real"    , a_real);
   /*---(set output file)----------------*/
   if (a_real == 'y')   strcpy (x_file, THEIA_RUNTIME);
   else                 strcpy (x_file, THEIA_URUNTIME);
   DEBUG_FILE   yLOG_info    ("x_file"    , x_file);
   /*---(header)-------------------------*/
   ystrlcpy (x_labels, RUN__entry ('f', -3), LEN_HALF);
   ystrlcpy (x_sizing, RUN__entry ('f', -1), LEN_HALF);
   sprintf (x_context, "max=%-2.2s,prv=%-2.2s", RUN_max_hint_get (), RUN_prev_get ());
   rc = BASE_header (x_file, x_title, x_labels, x_sizing, x_context, &f);
   DEBUG_PROG   yLOG_value   ("header"    , rc);
   --rce;  if (rc < 0 || f == NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read terminal)------------------*/
   for (i = 0; i < G_nrun; ++i) {
      if (G_runs [i].ru_verified != '°')  continue;
      if (c %  5 == 0)  fprintf (f, "\n");
      if (c % 25 == 0)  fprintf (f, "%s\n", RUN__entry ('F', -2));
      fprintf (f, "%s\n", RUN__entry ('F', i));
      ++c;
   }
   /*---(footer)-------------------------*/
   rc = BASE_footer  (c, G_nrun, &f);
   DEBUG_PROG   yLOG_value   ("footer"    , rc);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_FILE   yLOG_exit    (__FUNCTION__);
   return 0;
}



static void      o___END_OF_CODE_____________o (void) {;}
/*============================[[    en-code    ]]============================*/
