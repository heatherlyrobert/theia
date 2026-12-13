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



tACCESSOR MY;
char  G_print   [LEN_RECD]  = "";



/*====================------------------------------------====================*/
/*===----                            program                           ----===*/
/*====================------------------------------------====================*/
void  o___PROGRAM_________o () { return; }

static char s_version    [LEN_HUND];

char*        /*--> return versioning information ---------[ ------ [ ------ ]-*/
PROG_version       (void)
{
   char        t [LEN_LABEL] = "";
#if    __TINYC__ > 0
   strncpy (t, "[tcc built  ]", LEN_LABEL);
#elif  __GNUC__  > 0
   strncpy (t, "[gnu gcc    ]", LEN_LABEL);
#elif  __HEPH__  > 0
   strncpy (t, "[hephaestus ]", LEN_LABEL);
#else
   strncpy (t, "[unknown    ]", LEN_LABEL);
#endif
   snprintf (s_version, LEN_HUND, "%s   %s : %s", t, P_VERNUM, P_VERTXT);
   return s_version;
}



/*====================------------------------------------====================*/
/*===----                       pre-initialization                     ----===*/
/*====================------------------------------------====================*/
static void      o___PREINIT___________o (void) {;}

char       /*----: very first setup ------------------s-----------------------*/
PROG__header            (void)
{
   /*---(header)----------------------*/
   DEBUG_PROG   yLOG_enter (__FUNCTION__);
   /*---(versioning)------------------*/
   DEBUG_PROG   yLOG_info     ("purpose" , P_PURPOSE);
   DEBUG_PROG   yLOG_info     ("namesake", P_NAMESAKE);
   DEBUG_PROG   yLOG_info     ("heritage", P_HERITAGE);
   DEBUG_PROG   yLOG_info     ("imagery" , P_IMAGERY);
   DEBUG_PROG   yLOG_info     ("theia"   , PROG_version ());
   DEBUG_PROG   yLOG_note     ("custom core");
   DEBUG_PROG   yLOG_info     ("yURG"    , yURG_version      ());
   DEBUG_PROG   yLOG_info     ("ySTR"    , ySTR_version      ());
   DEBUG_PROG   yLOG_info     ("yLOG"    , yLOGS_version     ());
   DEBUG_PROG   yLOG_info     ("yENV"    , yENV_version      ());
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit  (__FUNCTION__);
   return 0;
}

char
PROG_debugging          (int a_argc, char *a_argv [])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(set mute)-----------------------*/
   yURG_all_mute ();
   /*---(start logger)-------------------*/
   rc = yURG_logger  (a_argc, a_argv);
   DEBUG_PROG   yLOG_value    ("logger"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(process urgents)----------------*/
   rc = yURG_urgs    (a_argc, a_argv);
   DEBUG_PROG   yLOG_value    ("urgents"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(show header)--------------------*/
   rc = PROG__header ();
   DEBUG_PROG   yLOG_value    ("header"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   return rc;
}



/*====================------------------------------------====================*/
/*===----                      startup functions                       ----===*/
/*====================------------------------------------====================*/
static void      o___STARTUP____________o (void) {;}

/*> char                                                                              <* 
 *> PROG__blocking          (void)                                                    <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-------------------------+/                                       <* 
 *>    char        rce         =    0;                                                <* 
 *>    char        rc          =    0;                                                <* 
 *>    char        c           =    0;                                                <* 
 *>    char        x_max       =   20;                                                <* 
 *>    char        x_tries     =    0;                                                <* 
 *>    tTSPEC      t;                                                                 <* 
 *>    int         i           =    0;                                                <* 
 *>    short       x_pid       =    0;                                                <* 
 *>    /+---(header)-------------------------+/                                       <* 
 *>    DEBUG_PROG   yLOG_enter    (__FUNCTION__);                                     <* 
 *>    /+---(get pid)------------------------+/                                       <* 
 *>    x_pid = getpid ();                                                             <* 
 *>    DEBUG_PROG   yLOG_value    ("x_pid"     , x_pid);                              <* 
 *>    --rce;  if (x_pid <= 0) {                                                      <* 
 *>       DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);                              <* 
 *>       return rce;                                                                 <* 
 *>    }                                                                              <* 
 *>    /+---(set intervolt)------------------+/                                       <* 
 *>    t.tv_sec  = 0;                                                                 <* 
 *>    t.tv_nsec = 100000000;  /+ tenth of a second +/                                <* 
 *>    /+---(check on duplicate)-------------+/                                       <* 
 *>    --rce;  for (i == 0; i < x_max; ++i) {                                         <* 
 *>       /+---(check)-----------------------+/                                       <* 
 *>       ++x_tries;                                                                  <* 
 *>       c = yEXEC_duplicate (P_BASENAME, x_pid, NULL);                              <* 
 *>       DEBUG_PROG   yLOG_value    ("duplicate" , c);                               <* 
 *>       if (c <= 0) {                                                               <* 
 *>          DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);                           <* 
 *>          return rce;                                                              <* 
 *>       }                                                                           <* 
 *>       if (c == 1)  break;                                                         <* 
 *>       /+---(sleep)-----------------------+/                                       <* 
 *>       rc = nanosleep (&t, NULL);                                                  <* 
 *>       DEBUG_PROG   yLOG_value    ("nanosleep" , rc);                              <* 
 *>       if (rc < 0) {                                                               <* 
 *>          DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);                           <* 
 *>          return rce;                                                              <* 
 *>       }                                                                           <* 
 *>       /+---(done)------------------------+/                                       <* 
 *>    }                                                                              <* 
 *>    /+---(check on duplicate)-------------+/                                       <* 
 *>    --rce;  if (rc != 1) {                                                         <* 
 *>       DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);                              <* 
 *>       return rce;                                                                 <* 
 *>    }                                                                              <* 
 *>    /+---(complete)-----------------------+/                                       <* 
 *>    DEBUG_PROG   yLOG_exit     (__FUNCTION__);                                     <* 
 *>    return x_tries;                                                                <* 
 *> }                                                                                 <*/

char
PROG__singular          (void)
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
PROG__term_type         (void)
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

char         /*--> initialize variables ------------------[ ------ [ ------ ]-*/
PROG__init              (int a_argc, char *a_argv [])
{
   /*---(locals)-------------------------*/
   char        rce         =  -10;
   char        rc          =    0;
   int         i           =    0;
   int         j           =    0;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter    (__FUNCTION__);
   /*---(check uid)----------------------*/
   rc = PROG__singular ();
   DEBUG_PROG   yLOG_value    ("singular"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check terminal)-----------------*/
   rc = PROG__term_type( );
   DEBUG_PROG   yLOG_value    ("term_type" , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(initialize)---------------------*/
   FORE_init  ();
   BACK_init  ();
   RUN_init   ();
   MY.my_identify = '·';
   /*> MY.my_theme    = 0;                                                            <*/
   MY.my_report   = '·';
   MY.my_here     = '·';
   ystrlcpy (MY.my_back_req, "·", LEN_TERSE);
   ystrlcpy (MY.my_fore_req, "·", LEN_TERSE);
   MY.my_desk     = -1;
   MY.my_eterm    = -1;
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit     (__FUNCTION__);
   return 0;
}

char
PROG__eterm_open        (char a_real)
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
   char        x_back      [LEN_TERSE] = "";
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(notice)-------------------------*/
   yURG_msg ('>', "theia --identify");
   /*---(set file)-----------------------*/
   if (a_real == 'y')  strcpy (x_file, "/tmp/theia_temp.txt");
   else                strcpy (x_file, "/tmp/theia_unit_temp.txt");
   /*---(get list))----------------------*/
   sprintf (x_cmd, "wmctrl -l -G | grep \"Eterm 0.9.7\" | grep \"0    0    .... 20  \" > %s", x_file);
   DEBUG_PROG   yLOG_info    ("x_cmd"     , x_cmd);
   rc = system (x_cmd);
   DEBUG_PROG   yLOG_value   ("system"    , rc);
   --rce;  if (rc < 0) {
      yURG_err (YURG_FATAL, "wmctrl -l -G query failed");
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(check output)-------------------*/
   c = yENV_lines (x_file);
   DEBUG_PROG   yLOG_value   ("c"         , c);
   --rce;  if (c < 1) {
      yURG_err (YURG_FATAL, "wmctrl query identified zero lines");
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   yURG_msg (' ', "   found %d lines", c);;
   /*---(open file)----------------------*/
   rc = yENV_open (x_file, "", 'w', &f);
   DEBUG_PROG   yLOG_info    ("open"      , rc);
   --rce;  if (rc < 0 || f == NULL) {
      yURG_err (YURG_FATAL, "wmctrl query could not be openned");
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read record)--------------------*/
   rc = yENV_read (f, '-', '-', '-', '-', NULL, NULL, x_recd, NULL, &x_len);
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
   yURG_msg (' ', "   returned (%d) %då%sæ", rc, x_len, x_recd);;
   /*---(close)--------------------------*/
   rc = yENV_close (&f);
   DEBUG_PROG   yLOG_info    ("close"     , rc);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(parse window id hex)------------*/
   sprintf (x_hex, "%-10.10s", x_recd);
   yURG_msg (' ', "   window å%sæ", x_hex);
   /*---(parse window width)-------------*/
   sprintf (t, "%-4.4s", x_recd + 24);
   x_wide = atoi (t);
   printf ("   width    å%sæ %d\n", t, x_wide);
   --rce;  if (x_wide < 592 && x_wide > 742) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   sprintf (MY.my_back_req, "%c", (x_wide - 592) / 6 + 'a');
   yURG_msg (' ', "   back   å%cæ", x_back);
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
   yURG_msg (' ', "   complete");
   /*> if (l > 0) {                                                                              <* 
    *>    if (strcmp (MY.my_back_req, "z") == 0) {                                               <* 
    *>       rc = RUN_read  (FILE_RUNTIME);                                                      <* 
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
    *>       strcpy (MY.my_back_req, "k");                                                       <* 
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
   ystrlcpy (MY.my_back_req, x_back, LEN_TERSE);
   ystrlcpy (MY.my_fore_req, "95"  , LEN_TERSE);
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
PROG__eterm_close       (void)
{
}

char         /*--> process the command line arguments ----[ ------ [ ------ ]-*/
PROG__args              (int a_argc, char *a_argv [])
{
   /*---(locals)-------------------------*/
   char       *a           = NULL;         /* current argument                    */
   int         i           = 0;            /* loop iterator -- arguments          */
   int         x_len       = 0;            /* argument length                     */
   int         x_total     = 0;             /* total args looked at           */
   int         x_args      = 0;             /* num args identified            */
   /*---(begin)--------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(process)------------------------*/
   for (i = 1; i < a_argc; ++i) {
      /*---(get next)--------------------*/
      a = a_argv[i];
      ++x_total;
      /*---(filter urgents)--------------*/
      if (a[0] == '@')  continue;
      /*---(prepare)---------------------*/
      x_len = strlen (a);
      DEBUG_ARGS   yLOG_info  ("argument"  , a);
      ++x_args;
      /*---(reporting)-------------------*/
      if      (strcmp (a, "--identify") == 0)    MY.my_identify = 'y';
      else if (strcmp (a, "--close"   ) == 0)    MY.my_identify = 'x';
      /*> else if (strcmp (a, "-w"        ) == 0)    MY.my_report   = 'w';               <*/
      /*> else if (strcmp (a, "--wide"    ) == 0)    MY.my_report = 'w';                 <* 
       *> else if (strcmp (a, "-e"        ) == 0)    MY.my_report = 'e';                 <* 
       *> else if (strcmp (a, "--every"   ) == 0)    MY.my_report = 'e';                 <* 
       *> else if (strcmp (a, "-n"        ) == 0)    MY.my_report = 'n';                 <* 
       *> else if (strcmp (a, "--narrow"  ) == 0)    MY.my_report = 'n';                 <* 
       *> else if (strcmp (a, "-t"        ) == 0)    MY.my_report = 't';                 <* 
       *> else if (strcmp (a, "--tiny"    ) == 0)    MY.my_report = 't';                 <* 
       *> else if (strcmp (a, "-b"        ) == 0)    MY.my_report = 'b';                 <* 
       *> else if (strcmp (a, "--backs"   ) == 0)    MY.my_report = 'b';                 <* 
       *> else if (strcmp (a, "-r"        ) == 0)    MY.my_report = 'r';                 <* 
       *> else if (strcmp (a, "--runtime" ) == 0)    MY.my_report = 'r';                 <* 
       *> else if (strcmp (a, "-f"        ) == 0)    MY.my_report = 'f';                 <* 
       *> else if (strcmp (a, "--fullsome") == 0)    MY.my_report = 'f';                 <* 
       else if (strcmp (a, "-q"        ) == 0)    MY.my_report = '!';                 <*/
      else if (strcmp (a, "--quarter" ) == 0)    MY.my_report = '!';
      else if (strcmp (a, "--backs"   ) == 0)    MY.my_report = 'b';
      /*> else if (strcmp (a, "--spin"    ) == 0)    MY.my_back_req = '*';               <*/
      else if (strcmp (a, "--export"  ) == 0)    MY.my_report = 'x';
      else if (strcmp (a, "--update"  ) == 0)    MY.my_here   = 'u';
      else if (strcmp (a, "--pager"   ) == 0)    MY.my_report = 'p';
      else if (strcmp (a, "--1st"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  0; }
      else if (strcmp (a, "--2nd"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  1; }
      else if (strcmp (a, "--3rd"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  2; }
      else if (strcmp (a, "--4th"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  3; }
      else if (strcmp (a, "--5th"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  4; }
      else if (strcmp (a, "--6th"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  5; }
      else if (strcmp (a, "--7th"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  6; }
      else if (strcmp (a, "--8th"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  7; }
      /*> else if (strcmp (a, "--big"     ) == 0)    MY.my_scale  = 0.500;            <*/
      /*> else if (strcmp (a, "--large"   ) == 0)    MY.my_scale  = 0.400;            <*/
      /*> else if (strcmp (a, "--medium"  ) == 0)    MY.my_scale  = 0.333;            <*/
      /*> else if (strcmp (a, "--small"   ) == 0)    MY.my_scale  = 0.250;            <*/
      /*> else if (strcmp (a, "--tiny"    ) == 0)    MY.my_scale  = 0.200;            <*/
      /*> else if (strcmp (a, "--micro"   ) == 0)    MY.my_scale  = 0.100;            <*/
      /*> else if (strcmp (a, "--nano"    ) == 0)    MY.my_scale  = 0.150;            <*/
      /*> else if (strcmp (a, "--one"     ) == 0)  { MY.my_range = 1; MY.my_ygrid = 1; MY.my_xgrid = 1; }   <*/
      /*> else if (strcmp (a, "--two"     ) == 0)  { MY.my_range = 2; MY.my_ygrid = 1; MY.my_xgrid = 2; }   <*/
      /*> else if (strcmp (a, "--three"   ) == 0)  { MY.my_range = 3; MY.my_ygrid = 1; MY.my_xgrid = 3; }   <*/
      /*> else if (strcmp (a, "--all"     ) == 0)  { MY.my_range = 8; MY.my_ygrid = 2; MY.my_xgrid = 4; }   <*/
      /*> else if (strcmp (a, "--list"    ) == 0)    MY.my_list  = 'y';               <*/
      /*> else if (strcmp (a, "--extra"   ) == 0)    MY.my_extra = 'y';               <*/
      /*---(background)------------------*/
      else if (x_len == 1 && a [0] >= 'a' && a [0] <= 'z') strcpy (MY.my_back_req, a);
      else if (x_len == 2 && strchr ("abcdefghijklmnopqrstuvwxyz", a [0]) != 0 &&
            strchr ("[-+]", a [1]) != NULL)
         ystrlcpy (MY.my_back_req, a, LEN_TERSE);
      /*---(foreground)------------------*/
      else if (x_len == 2 && strchr ("0123456789abcdef", a [0]) != 0 &&
            strchr ("0123456789abcdef", a [1]) != 0)
         ystrlcpy (MY.my_fore_req, a, LEN_TERSE);
      /*---(unknown)---------------------*/
      else {
         ystrlcpy (MY.my_shortcut, a, LEN_LABEL);
         DEBUG_ARGS   yLOG_info   ("shortcut"  , MY.my_shortcut);
      }
   }
   /*---(summarize)----------------------*/
   DEBUG_ARGS   yLOG_value  ("entries"   , x_total);
   DEBUG_ARGS   yLOG_value  ("arguments" , x_args);
   DEBUG_ARGS   yLOG_char   ("identify"  , MY.my_identify);
   DEBUG_ARGS   yLOG_char   ("report"    , MY.my_report);
   DEBUG_ARGS   yLOG_char   ("here"      , MY.my_here);
   DEBUG_ARGS   yLOG_value  ("desk"      , MY.my_desk);
   /*> DEBUG_ARGS   yLOG_double ("scale"     , MY.my_scale);                          <*/
   /*> DEBUG_ARGS   yLOG_value  ("range"     , MY.my_range);                          <*/
   /*> DEBUG_ARGS   yLOG_value  ("ygrid"     , MY.my_ygrid);                          <*/
   /*> DEBUG_ARGS   yLOG_value  ("xgrid"     , MY.my_xgrid);                          <*/
   /*> DEBUG_ARGS   yLOG_char   ("list"      , MY.my_list);                           <*/
   /*> DEBUG_ARGS   yLOG_char   ("extra"     , MY.my_extra);                          <*/
   DEBUG_ARGS   yLOG_info   ("back_req"  , MY.my_back_req);
   DEBUG_ARGS   yLOG_info   ("fore_req"  , MY.my_fore_req);
   DEBUG_ARGS   yLOG_info   ("shortcut"  , MY.my_shortcut);
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char         /*--> final initialization steps ------------[ ------ [ ------ ]-*/
PROG__begin             (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char       *x_file      = "/tmp/theia.txt";
   char        x_recd      [LEN_RECD]  = "";
   char        x_ref       [LEN_LABEL] = "";
   char        t           [LEN_LABEL] = "";
   short       c           =    0;
   char        x_back      =  '-';
   char       *p           = NULL;
   FILE       *f           = NULL;
   int         l           =    0;
   int         n           =   -1;
   /*---(begin)--------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(new terminal action)------------*/
   if (MY.my_identify == 'y') {
      printf ("identifying\n");
      system ("wmctrl -l -G | grep \"Eterm 0.9.7\" | grep \"0    0    .... 20  \" > /tmp/theia.txt");
      c = yENV_lines (x_file);
      if (c > 0)  f = fopen (x_file, "rt");
      if (f != NULL) {
         printf ("theia --identify\n");
         printf ("   found %d lines\n", c);;
         fgets (x_recd, LEN_RECD, f);
         rc = fclose (f);
         l = strlen (x_recd);
         if (l > 1 && x_recd [l - 1] == '\n')  x_recd [--l] = '\0';
         printf ("   returned å%sæ\n", x_recd);
         if (l > 0) {
            sprintf (x_ref, "%-10.10s", x_recd);
            printf ("   window   å%sæ\n", x_ref);
            sprintf (t, "%-4.4s", x_recd + 24);
            printf ("   width    å%sæ\n", t);
            c  = atoi (t);
            if (c >= 592 && c <= 742) {
               sprintf (MY.my_back_req, "%c", (c - 592) / 6 + 'a');
               printf ("   back      %s\n", MY.my_back_req);
            }
            if (strcmp (MY.my_back_req, "z") == 0) {
               rc = RUN_read  (FILE_RUNTIME);
               printf ("read %d\n", rc);
               DEBUG_PROG   yLOG_value   ("read"      , rc);
               n  = RUN_by_sticky (x_ref);
               printf ("sticky %d\n", n);
               DEBUG_PROG   yLOG_value   ("n"         , n);
               if (n >= 0) {
                  DEBUG_PROG   yLOG_note    ("already exists");
                  DEBUG_PROG   yLOG_exit    (__FUNCTION__);
                  return 1;
               }
               RUN_reinit ();
               strcpy (MY.my_back_req, "k");
               sprintf (x_recd, "wmctrl -i -r %s -e 0,350,720,709,30  2>&1 > /dev/null", x_ref);
               system (x_recd);
               sprintf (x_recd, "wmctrl -i -r %s -b add,sticky        2>&1 > /dev/null", x_ref);
               system (x_recd);
               sprintf (x_recd, "wmctrl -i -r %s -b add,above         2>&1 > /dev/null", x_ref);
               printf ("system window\n");
            } else {
               sprintf (x_recd, "wmctrl -i -r %s -e 0,150,100,529,383 2>&1 > /dev/null", x_ref);
            }
            system (x_recd);
         }
      }
      ystrlcpy (MY.my_fore_req, "95", LEN_TERSE);
   }
   if (MY.my_identify == 'x') {
      DEBUG_PROG   yLOG_note    ("updating after close of eterm window");
      rc = RUN_read  (FILE_RUNTIME);
      rc = yEXEC_find_my_eterm (getpid (), &(MY.my_eterm));
      DEBUG_PROG   yLOG_value    ("my_eterm"  , rc);
      --rce;  if (rc < 0) {
         DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
         return rce;
      }
      DEBUG_PROG   yLOG_value    ("eterm"     , MY.my_eterm);
      rc = RUN_by_eterm (MY.my_eterm, NULL, NULL, NULL, NULL);
      DEBUG_PROG   yLOG_value    ("by_eterm"  , rc);
      --rce;  if (rc < 0) {
         DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
         return rce;
      }
      n = rc;
      rc = RUN_clear  (n);
      /*> rc = RUN_gather ();                                                         <*/
      rc = RUN_write (FILE_RUNTIME);
      DEBUG_PROG   yLOG_exit    (__FUNCTION__);
      return 1;
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
PROG_startup            (int a_argc, char *a_argv [])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)----------------------*/
   yURG_stage_check (YURG_BEG);
   DEBUG_PROG  yLOG_enter   (__FUNCTION__);
   /*---(initialize)---------------------*/
   rc = PROG__init   (a_argc, a_argv);
   DEBUG_PROG   yLOG_value    ("init"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(arguments)----------------------*/
   rc = PROG__args   (a_argc, a_argv);
   DEBUG_PROG   yLOG_value    ("args"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(begin)--------------------------*/
   rc = PROG__begin  ();
   DEBUG_PROG   yLOG_value    ("begin"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG  yLOG_exit  (__FUNCTION__);
   yURG_stage_check (YURG_MID);
   return rc;
}



/*====================------------------------------------====================*/
/*===----                       execution support                      ----===*/
/*====================------------------------------------====================*/
static void      o___EXECUTION__________o (void) {;}

char
PROG_dawn               (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        n           =    0;
   char        x_name      [LEN_HUND]  = "";
   char        x_desk      =    0;
   /*---(begin)--------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(configure)----------------------*/
   rc = CONF_read (FILE_SCHEMES);
   DEBUG_PROG   yLOG_value    ("conf"      , rc);
   if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check terminal type)------------*/
   rc = RUN_read  (FILE_RUNTIME);
   DEBUG_PROG   yLOG_value    ("run"       , rc);
   rc = yEXEC_find_my_eterm (getpid (), &(MY.my_eterm));
   DEBUG_PROG   yLOG_value    ("my_eterm"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG   yLOG_value    ("eterm"     , MY.my_eterm);
   rc = RUN_by_eterm (MY.my_eterm, NULL, NULL, NULL, NULL);
   DEBUG_PROG   yLOG_value    ("by_eterm"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   n = rc;
   ystrlcpy (MY.my_back_act, G_runs [n].ru_back, LEN_TERSE);
   ystrlcpy (MY.my_fore_act, G_runs [n].ru_fore, LEN_TERSE);
   yX11_win_whoami (&(MY.my_winid), &(MY.my_desk), NULL, NULL, NULL, NULL);
   /*> printf ("MY.desk  = %d\n", MY.my_desk);                                           <*/
   /*> yX11_win_whoami (&(MY.my_winid), &x_desk, NULL, NULL, NULL, NULL);          <*/
   /*> printf ("MY.my_winid   = %ld (%1d) %s\n", MY.my_winid, x_desk, x_name);                  <*/
   /*> sprintf (t, "wmctrl -i -r %ld -T \"YOU ARE HERE\"", MY.my_winid);                   <* 
    *> system (t);                                                                    <*/
   /*> RUN_gather ();                                                              <*/
   /*> printf ("rpid     = %d\n", getpid ());                                         <*/
   /*> printf ("my my_eterm = %d\n", MY.my_eterm);                                          <*/
   /*> printf ("back     = %c\n", MY.my_back_act);                                       <*/
   /*> printf ("fore     = %s\n", MY.my_fore_act);                                       <*/
   /*> BACK_report ("(stdout)");                                                          <*/
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
PROG_pseudo             (int a_argc, char *a_argv [])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         = -10;           /* return code for errors         */
   char        rc          =   0;           /* generic return code            */
   char        n           =   0;
   /*---(preprare)-----------------------*/
   rc = PROG_debugging (a_argc, a_argv );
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
   if (MY.my_eterm > 0)  {
      if (strcmp (MY.my_back_req, "·") != 0) {
         BACK_set (MY.my_back_req);
      }
   }
   if (strcmp (MY.my_fore_req, "·") != 0) {
      FORE_set (MY.my_fore_req);
   }
   DEBUG_PROG   yLOG_char     ("report"    , MY.my_report);
   switch (MY.my_report) {
   case  '·' : break;
   case  '!' : REPORT_quarter (MY.my_fore_act);      break;
               /*> case  'p' : PAGE_single ();                    break;                          <*/
               /*> case  'P' : PAGE_multi  ();                    break;                          <*/
   case  'b' : BACK_report ("(stdout)");              break;
   }
   if (strcmp (MY.my_shortcut, "") != 0) {
      DEBUG_PROG   yLOG_note     ("running a goto");
      DEBUG_PROG   yLOG_info     ("shortcut"  , MY.my_shortcut);
      n = RUN_by_purpose (MY.my_shortcut, NULL, NULL, NULL, NULL, NULL);
      DEBUG_PROG   yLOG_value    ("n"         , n);
      if (n >= 0) {
         DEBUG_PROG   yLOG_value    ("r_winid"   , G_runs [n].ru_winid);
         rc = yX11_win_goto (G_runs [n].ru_winid);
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
PROG_dusk               (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        n           =    0;
   char        m           =    0;
   /*---(begin)--------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(configure)----------------------*/
   if (MY.my_eterm > 0) {
      if (strcmp (MY.my_back_req, "·") != NULL || strcmp (MY.my_fore_req, "·") != NULL) {
         n = RUN_by_eterm (MY.my_eterm, NULL, NULL, NULL, NULL);
         if (strcmp (MY.my_back_req, "·") != NULL) {
            m = BACK_by_abbr  (MY.my_back_req, NULL, NULL, NULL, NULL, NULL);
            ystrlcpy (G_runs [n].ru_back, G_backs [m].bg_terse, LEN_TERSE);
         }
         if (strcmp (MY.my_fore_req, "·") != NULL) {
            m = FORE_by_abbr (MY.my_fore_req, 0, NULL, NULL, NULL, NULL, NULL);
            ystrlcpy (G_runs [n].ru_fore, G_fores [m].fg_abbr, LEN_TERSE);
         }
         RUN_write (FILE_RUNTIME);
      }
      else if (MY.my_here != '·') {
         RUN_write (FILE_RUNTIME);
      }
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                        program shutdown                      ----===*/
/*====================------------------------------------====================*/
static void      o___SHUTDOWN________________o (void) {;}

char       /*----: drive the program closure activities ----------------------*/
PROG__end               (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(shutdown)--------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char             /* [------] drive the program closure activities ------------*/
PROG_shutdown           (void)
{
   /*---(stage-check)--------------------*/
   yURG_stage_check (YURG_END);
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter    (__FUNCTION__);
   PROG__end ();
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit     (__FUNCTION__);
   DEBUG_PROG   yLOGS_end    ();
   return 0;
}
