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
BASE_singular           (void)
{
   /*---(locals)-------------------------*/
   char        rce         =  -10;
   int         x_running   =    0;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter    (__FUNCTION__);
   /*---(check uid)----------------------*/
   --rce;  if (getuid () != 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check for normal version)-------*/
   x_running = yEXEC_find ("theia", NULL);
   DEBUG_PROG   yLOG_value   ("x_running" , x_running);
   --rce;  if (x_running > 1) {
      printf ("already running in normal mode\n");
      DEBUG_PROG   yLOG_note    ("already running in normal mode");
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check for debug version)--------*/
   x_running = yEXEC_find ("theia_debug", NULL);
   DEBUG_PROG   yLOG_value   ("x_running" , x_running);
   --rce;  if (x_running > 1) {
      printf ("already running in debug mode\n");
      DEBUG_PROG   yLOG_note    ("already running in debug mode");
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit     (__FUNCTION__);
   return 0;
}

char
BASE_term_type          (void)
{
   /*---(locals)-------------------------*/
   char        rce         =  -10;
   char        x_term      [LEN_LABEL] = "";
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter    (__FUNCTION__);
   /*---(locals)-------------------------*/
   strcpy   (x_term, "");
   ystrlcpy (x_term, getenv ("TERM"), LEN_LABEL);
   DEBUG_PROG   yLOG_info     ("TERM"      , x_term);
   --rce;  if (strcmp (x_term, "linux") == 0) {
      printf ("theia : not an Eterm, no action\n");
      DEBUG_PROG   yLOG_note    ("using linux console (not supported)");
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   } else if  (strcmp (x_term, "Eterm") == 0) {
      DEBUG_PROG   yLOG_note    ("using eterm");
   } else {
      printf ("theia : unknown terminal type, no action\n");
      DEBUG_PROG   yLOG_note    ("unknown terminal type");
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit     (__FUNCTION__);
   return 0;
}

char
BASE_eterm_identify     (char a_real)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        rc_open     =    0;
   char        x_file      [LEN_HUND]  = "";
   char        x_cmd       [LEN_FULL]  = "";
   int         c           =    0;
   FILE       *f           = NULL;
   char        x_recd      [LEN_RECD]  = "";
   int         x_len       =    0;
   char        x_hex       [LEN_LABEL] = "";
   char        t           [LEN_TERSE] = "";
   int         x_wide      =    0;
   char        x_back      [LEN_SHORT] = "";
   double      v           =  0.0;
   char        x_entry     [LEN_HUND]  = "";
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(notice)-------------------------*/
   yURG_msg ('>', "theia --identify");
   /*---(set file)-----------------------*/
   DEBUG_PROG   yLOG_char    ("a_real"    , a_real);
   if (a_real == 'y')  strcpy (x_file, THEIA_TEMP);
   else                strcpy (x_file, THEIA_UTEMP);
   DEBUG_PROG   yLOG_info    ("x_file"    , x_file);
   /*---(get list))----------------------*/
   if (a_real == 'y') {
      DEBUG_PROG   yLOG_note    ("generating wmctrl source file");
      sprintf (x_cmd, "wmctrl -l -G | grep \"Eterm 0.9.7\" | grep \"0    0    .... 20  \" > %s", x_file);
      DEBUG_PROG   yLOG_info    ("x_cmd"     , x_cmd);
      rc = system (x_cmd);
      DEBUG_PROG   yLOG_value   ("system"    , rc);
      --rce;  if (rc < 0) {
         yURG_err (YURG_FATAL, "wmctrl -l -G query failed");
         DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(check output)-------------------*/
   c = yENV_lines (x_file);
   DEBUG_PROG   yLOG_value   ("c"         , c);
   yURG_msg ('-', "found %d lines", c);;
   --rce;  if (c < 1) {
      yURG_err (YURG_FATAL, "wmctrl query identified zero lines");
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(open file)----------------------*/
   rc = yENV_open (x_file, "", 'r', &f);
   DEBUG_PROG   yLOG_info    ("open"      , rc);
   --rce;  if (rc < 0 || f == NULL) {
      yURG_err (YURG_FATAL, "wmctrl query could not be openned");
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read record)--------------------*/
   rc = yENV_read (f, 'y', 'y', 'y', 'y', NULL, NULL, x_recd, NULL, &x_len);
   DEBUG_PROG   yLOG_value   ("read"      , rc);
   --rce;  if (rc <  0) {
      DEBUG_PROG   yLOG_note    ("trouble reading");
      rc = yENV_close (&f);
      yURG_err (YURG_FATAL, "trouble reading file");
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (rc == RC_DONE) {
      DEBUG_PROG   yLOG_note    ("already at end-of-file");
      rc = yENV_close (&f);
      yURG_err (YURG_FATAL, "no records found");
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG   yLOG_complex ("x_recd"    , "%3då%sæ", x_len, x_recd);
   yURG_msg ('-', "returned (%d) %då%sæ", rc, x_len, x_recd);;
   /*---(close)--------------------------*/
   rc = yENV_close (&f);
   DEBUG_PROG   yLOG_info    ("close"     , rc);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(parse window id hex)------------*/
   sprintf (x_hex, "%-10.10s", x_recd);
   yURG_msg ('-', "hex    å%sæ", x_hex);
   yconv_2hex (x_hex, NULL, &v);
   yURG_msg ('-', "winid  å%dæ", (int) v);
   /*---(parse window width)-------------*/
   sprintf (t, "%-4.4s", x_recd + 24);
   x_wide = atoi (t);
   yURG_msg ('-', "width  å%sæ %d", t, x_wide);
   --rce;  if (x_wide < 592 && x_wide > 742) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(back)---------------------------*/
   sprintf (x_back, "%c", (x_wide - 592) / 6 + 'a');
   rc = BACK_by_abbr (x_back, NULL, NULL, NULL, NULL, x_entry);
   yURG_msg ('-', "back   å%sæ", x_entry);
   /*---(move window into place)---------*/
   sprintf (x_cmd, "wmctrl -i -r %s -e 0,150,100,529,383 > /dev/null  2>&1", x_hex);
   DEBUG_PROG   yLOG_info    ("x_cmd"     , x_cmd);
   rc = system (x_cmd);
   DEBUG_PROG   yLOG_value   ("system"    , rc);
   --rce;  if (rc < 0) {
      yURG_err (YURG_FATAL, "wmctrl failed to move windo into place");
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(apply configuration)------------*/
   rc = BACK_set  (x_back, NULL);
   DEBUG_PROG   yLOG_value   ("back"      , rc);
   rc = FORE_set  ("95");
   DEBUG_PROG   yLOG_value   ("fore"      , rc);
   /*---(done)---------------------------*/
   yURG_msg ('-', "complete");
   yURG_msg (' ', "");
   /*> if (l > 0) {                                                                              <* 
    *>    if (strcmp (MY.my_back, "z") == 0) {                                               <* 
    *>       rc = EXIM_read  ('y');                                                                   <* 
    *>       printf ("read %d\n", rc);                                                           <* 
    *>       DEBUG_PROG   yLOG_value   ("read"      , rc);                                       <* 
    *>       n  = RUN_by_sticky (x_hex);                                                         <* 
    *>       printf ("sticky %d\n", n);                                                          <* 
    *>       DEBUG_PROG   yLOG_value   ("n"         , n);                                        <* 
    *>       if (n >= 0) {                                                                       <* 
    *>          DEBUG_PROG   yLOG_note    ("already exists");                                    <* 
    *>          DEBUG_PROG   yLOG_exit    (__FUNCTION__);                                        <* 
    *>          return 1;                                                                        <* 
    *>       }                                                                                   <* 
    *>       RUN_reinit ();                                                                      <* 
    *>       strcpy (MY.my_back, "k");                                                       <* 
    *>       sprintf (x_recd, "wmctrl -i -r %s -e 0,350,720,709,30  2>&1 > /dev/null", x_hex);   <* 
    *>       system (x_recd);                                                                    <* 
    *>       sprintf (x_recd, "wmctrl -i -r %s -b add,sticky        2>&1 > /dev/null", x_hex);   <* 
    *>       system (x_recd);                                                                    <* 
    *>       sprintf (x_recd, "wmctrl -i -r %s -b add,above         2>&1 > /dev/null", x_hex);   <* 
    *>       printf ("system window\n");                                                         <* 
    *>    } else {                                                                               <* 
    *>       sprintf (x_recd, "wmctrl -i -r %s -e 0,150,100,529,383 2>&1 > /dev/null", x_hex);   <* 
    *>    }                                                                                      <* 
    *>    system (x_recd);                                                                       <* 
    *> }                                                                                         <*/
   /*---(save colors)--------------------*/
   ystrlcpy (MY.my_back, x_back, LEN_SHORT);
   ystrlcpy (MY.my_fore, "95"  , LEN_TERSE);
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
BASE_header             (char a_file [LEN_PATH], char a_title [LEN_HUND], char a_labels [LEN_HALF], char a_sizing [LEN_HALF], char a_critical [LEN_LABEL], FILE **b_file)
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   FILE       *f           = NULL;
   char        x_host      [LEN_HUND]  = "";
   char        x_heart     [LEN_HUND]  = "";
   /*---(defense)------------------------*/
   --rce;  if (b_file   == NULL)  return rce;
   --rce;  if (*b_file  != NULL)  return rce;
   --rce;  if (a_file   == NULL)  return rce;
   --rce;  if (a_title  == NULL)  return rce;
   /*---(open report)--------------------*/
   rc = yENV_open (a_file, "", 'w', &f);
   DEBUG_PROG   yLOG_value   ("open"      , rc);
   --rce;  if (rc < 0 || f == NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(heartbeat)----------------------*/
   gethostname (x_host, LEN_HUND);
   yEXEC_heartbeat (getpid (), 0, NULL, NULL, x_heart);
   /*---(file header)--------------------*/
   fprintf (f, "#!%s\n"                   , P_FULLPATH);
   fprintf (f, "\n");
   fprintf (f, "#ö origin···´··å%sæ\n"    , P_FORMAL);
   fprintf (f, "#÷ focus····´··å%sæ\n"    , P_PURPOSE);
   fprintf (f, "#ý version··´··å%s: %sæ\n", P_VERNUM, P_VERTXT);
   fprintf (f, "#î time·····´··å%sæ\n"    , x_heart);
   fprintf (f, "#ó machine··´··å%sæ\n"    , x_host);
   fprintf (f, "#ø process··´··å%dæ\n"    , getpid ());
   fprintf (f, "\n");
   fprintf (f, "#ú title····´··å%sæ\n"    , a_title);
   if (a_labels   != NULL)  fprintf (f, "#ò labels···´··å%sæ\n"    , a_labels);
   if (a_sizing   != NULL)  fprintf (f, "#ù sizing···´··å%sæ\n"    , a_sizing);
   if (a_critical != NULL)  fprintf (f, "#ñ critical·´··å%sæ\n"    , a_critical);
   /*---(save-back)----------------------*/
   *b_file = f;
   /*---(complete)-----------------------*/
   return 0;
}

char
BASE_footer             (int a_count, int a_total, FILE **b_file)
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   FILE       *f           = NULL;
   /*---(defense)------------------------*/
   --rce;  if (b_file   == NULL)  return rce;
   --rce;  if (*b_file  == NULL)  return rce;
   /*---(prepare)------------------------*/
   f = *b_file;
   /*---(file footer)--------------------*/
   fprintf (f, "\n");
   fprintf (f, "#ð included·´··å%dæ\n"    , a_count);
   fprintf (f, "#ÿ total····´··å%dæ\n"    , a_total);
   fprintf (f, "## end-of-file.  fatto, completare, finito, morto, sepolta, y la signora grassa sta cantando ;)\n");
   /*---(push to disk)-------------------*/
   fflush  (f);
   /*---(close)--------------------------*/
   rc = yENV_close (&f);
   DEBUG_PROG   yLOG_value   ("close"     , rc);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)----------------------*/
   *b_file = f;
   /*---(complete)-----------------------*/
   return 0;
}


static void      o___END_OF_CODE_____________o (void) {;}
/*============================[[    en-code    ]]============================*/
