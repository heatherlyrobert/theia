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
BASE_arg_check          (char a_arg  [LEN_HUND])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_len       =    0;
   char        x_1st       =  '-';
   char        x_2nd       =  '-';
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_PROG   yLOG_point   ("a_arg"      , a_arg);
   --rce;  if (a_arg  == NULL) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   DEBUG_PROG   yLOG_info    ("a_arg"      , a_arg);
   x_len = strlen (a_arg);
   DEBUG_PROG   yLOG_value   ("x_len"      , x_len);
   if (x_len != 2) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(check details)------------------*/
   x_1st = a_arg [0];
   DEBUG_PROG   yLOG_char    ("x_1st"      , x_1st);
   if (strchr (YSTR_LOWER, x_1st) == NULL) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   x_2nd = a_arg [1];
   DEBUG_PROG   yLOG_char    ("x_2nd"      , x_2nd);
   if (strchr (YSTR_LOWER, x_2nd) == NULL) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(save-back)----------------------*/
   ystrlcpy (MY.my_rhint, a_arg, LEN_SHORT);
   if (MY.my_action == '·')  MY.my_action = ACT_GOTO;
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 1;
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
   int         x_pid       =    0;
   int         x_eterm     =    0;
   long        x_winid     =    0;
   char        x_hex       [LEN_LABEL] = "";
   char        t           [LEN_TERSE] = "";
   int         x_wide      =    0;
   char        x_back      [LEN_SHORT] = "";
   char        x_terse     [LEN_TERSE] = "";
   double      v           =  0.0;
   char        x_entry     [LEN_HUND]  = "";
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(notice)-------------------------*/
   yURG_msg_live ();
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
   DEBUG_PROG   yLOG_value   ("open"      , rc);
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
   DEBUG_PROG   yLOG_value   ("close"     , rc);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(parse window id hex)------------*/
   sprintf (x_hex, "%-10.10s", x_recd);
   yURG_msg ('-', "hex    å%sæ", x_hex);
   yconv_2hex (x_hex, NULL, &v);
   x_winid = (int) v;
   yURG_msg ('-', "winid  å%dæ", x_winid);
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
   rc = BACK_by_abbr (x_back, x_terse, NULL, NULL, NULL, x_entry);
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
   /*---(done)---------------------------*/
   yURG_msg ('-', "complete");
   yURG_msg (' ', "");
   /*---(shut down noise)----------------*/
   yURG_msg_mute ();
   /*---(save-off)-----------------------*/
   x_pid   = getpid ();
   DEBUG_PROG   yLOG_value   ("x_pid"     , x_pid);
   rc = yEXEC_find_my_eterm (x_pid, &x_eterm);
   DEBUG_PROG   yLOG_value   ("find eterm", rc);
   DEBUG_PROG   yLOG_value   ("x_eterm"   , x_eterm);
   rc = RUN_add_eterm (x_eterm);
   DEBUG_PROG   yLOG_value   ("add"       , rc);
   rc = RUN_add_yexec  (x_eterm, x_winid, "", 0, 0, 0, "", "", '´', NULL);
   DEBUG_PROG   yLOG_value   ("yexec"     , rc);
   rc = RUN_add_colors  ('y', x_eterm, x_terse, "97");
   /*---(save colors)--------------------*/
   ystrlcpy (MY.my_rback, x_back, LEN_SHORT);
   ystrlcpy (MY.my_rfore, "97"  , LEN_SHORT);
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
BASE_header             (char a_file [LEN_PATH], char a_title [LEN_HUND], char a_labels [LEN_HALF], char a_sizing [LEN_HALF], char a_context [LEN_LABEL], FILE **b_file)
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
   if (a_context  != NULL)  fprintf (f, "#ñ context··´··å%sæ\n"    , a_context);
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

char
BASE_spin               (void)
{
   /*---(locals)-----------+-----------+-*/
   char        rc          =    0;
   char        x_orig      [LEN_TERSE] = "";
   char        x_abbr      [LEN_SHORT] = "";
   char        x_entry     [LEN_HUND]  = "";
   int         l           =    0;
   char        c           =    0;
   /*---(save original)------------------*/
   rc = RUN_by_eterm (MY.my_eterm, NULL, x_orig, NULL, NULL);
   /*---(walk colors)--------------------*/
   rc = BACK_by_cursor ('[', x_abbr, NULL, NULL, NULL, NULL, x_entry);
   while (rc >= 0) {
      rc = BACK_set (x_abbr, NULL);
      l = strlen (x_abbr);
      if (l == 1) {
         ++c;
         printf ("%s\n", x_entry);
         usleep (1000000);
      }
      rc = BACK_by_cursor ('>', x_abbr, NULL, NULL, NULL, NULL, x_entry);
   }
   /*---(set back to original)-----------*/
   rc = BACK_set (NULL, x_orig);
   /*---(complete)-----------------------*/
   return c;
}


static void      o___END_OF_CODE_____________o (void) {;}
/*============================[[    en-code    ]]============================*/
