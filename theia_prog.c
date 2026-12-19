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
   /*---(log start time)-----------------*/
   rc = yENV_mbeg ();
   DEBUG_PROG   yLOG_value    ("begin"     , rc);
   /*---(mute)---------------------------*/
   yURG_all_mute ();
   /*---(check uid)----------------------*/
   rc = yEXEC_only_one (P_BASENAME, getpid (), 0.1, 20);
   DEBUG_PROG   yLOG_value    ("only_one"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check terminal)-----------------*/
   rc = BASE_term_type ();
   DEBUG_PROG   yLOG_value    ("term_type" , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(clear data structures)----------*/
   FORE_init  ();
   BACK_init  ();
   RUN_init   ();
   /*---(configure)----------------------*/
   MY.my_desk     =  0;
   MY.my_winid    = -1;
   ystrlcpy (MY.my_cback, "", LEN_SHORT);
   ystrlcpy (MY.my_cfore, "", LEN_SHORT);
   MY.my_eterm    = -1;
   MY.my_action   = '·';
   MY.my_report   = '·';
   ystrlcpy (MY.my_rback, "", LEN_SHORT);
   ystrlcpy (MY.my_rfore, "", LEN_SHORT);
   ystrlcpy (MY.my_rhint, "", LEN_SHORT);
   MY.my_runtime  = '·';
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit     (__FUNCTION__);
   return 0;
}

char         /*--> process the command line arguments ----[ ------ [ ------ ]-*/
PROG__args              (int a_argc, char *a_argv [])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =    0;
   char       *a           = NULL;
   int         i           =    0;
   int         x_len       =    0;
   int         x_total     =    0;
   int         x_args      =    0;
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
      /*---(background colors)-----------*/
      rc = BACK_arg_check (a);
      if (rc == 1)  continue;
      /*---(foreground colors)-----------*/
      rc = FORE_arg_check (a);
      if (rc == 1)  continue;
      /*---(hint)------------------------*/
      rc = BASE_arg_check (a);
      if (rc == 1)  continue;
      /*---(actions)---------------------*/
      if      (strcmp (a, "--identify") == 0)    MY.my_action  = ACT_IDENTIFY;
      else if (strcmp (a, "--close"   ) == 0)    MY.my_action  = ACT_CLOSE;
      else if (strcmp (a, "--spin"    ) == 0)    MY.my_action  = ACT_SPIN;
      else if (strcmp (a, "--update"  ) == 0)    MY.my_action  = ACT_UPDATE;
      else if (strcmp (a, "--reset"   ) == 0)    MY.my_action  = ACT_RESET;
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
       *> else if (strcmp (a, "-q"        ) == 0)    MY.my_report = '!';                 <*/
      /*> else if (strcmp (a, "--update"  ) == 0)    MY.my_here   = 'u';              <*/
      /*---(reporting)-------------------*/
      else if (strcmp (a, "--quarter" ) == 0)    MY.my_report  = 'q';
      else if (strcmp (a, "--backs"   ) == 0)    MY.my_report  = 'b';
      else if (strcmp (a, "--fores"   ) == 0)    MY.my_report  = 'f';
      else if (strcmp (a, "--runs"    ) == 0)    MY.my_report  = 'r';
      else if (strcmp (a, "--export"  ) == 0)    MY.my_report  = 'x';
      else if (strcmp (a, "--runtime" ) == 0)    MY.my_runtime = 'y';
      /*---(transparency)----------------*/
      else if (strcmp (a, "--off"     ) == 0)    printf ("\e]6;0;0\a");
      else if (strcmp (a, "--on"      ) == 0)    printf ("\e]6;0;1\a");
      /*---(foreground white)------------*/
      else if (strcmp (a, "--white++" ) == 0)    printf ("\e]10;#ffffff\a");
      else if (strcmp (a, "--white+"  ) == 0)    printf ("\e]10;#cccccc\a");
      else if (strcmp (a, "--white"   ) == 0)    printf ("\e]10;#999999\a");
      /*---(background black)------------*/
      else if (strcmp (a, "--black++" ) == 0)    printf ("\e]11;#444444\a");
      else if (strcmp (a, "--black+"  ) == 0)    printf ("\e]11;#222222\a");
      else if (strcmp (a, "--black"   ) == 0)    printf ("\e]11;#000000\a");
      /*---(unknown)---------------------*/
      /*> else {                                                                      <* 
       *>    ystrlcpy (MY.my_shortcut, a, LEN_LABEL);                                 <* 
       *>    DEBUG_ARGS   yLOG_info   ("shortcut"  , MY.my_shortcut);                 <* 
       *> }                                                                           <*/
   }
   /*---(summarize)----------------------*/
   DEBUG_ARGS   yLOG_value  ("entries"   , x_total);
   DEBUG_ARGS   yLOG_value  ("arguments" , x_args);
   DEBUG_ARGS   yLOG_char   ("action"    , MY.my_action);
   DEBUG_ARGS   yLOG_char   ("report"    , MY.my_report);
   DEBUG_ARGS   yLOG_info   ("back_req"  , MY.my_rback);
   DEBUG_ARGS   yLOG_info   ("fore_req"  , MY.my_rfore);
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
   /*---(get X11 connected)--------------*/
   rc = yX11_start_unit ();
   DEBUG_PROG   yLOG_value    ("start"     , rc);
   if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(configure)----------------------*/
   rc = CONF_read ('y');
   DEBUG_PROG   yLOG_value    ("conf"      , rc);
   if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read ttys)----------------------*/
   rc = EXIM_read ('y');
   DEBUG_PROG   yLOG_value    ("import"    , rc);
   if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(find all eterms)----------------*/
   rc = YEXEC_get_eterms ();
   DEBUG_PROG   yLOG_value    ("eterms"    , rc);
   if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(add eterm details)--------------*/
   rc = YEXEC_detail_out ();
   DEBUG_PROG   yLOG_value    ("detail"    , rc);
   if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(add visual data)----------------*/
   rc = YX11_gather_visual ();
   DEBUG_PROG   yLOG_value    ("visual"    , rc);
   if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(get my eterm)-------------------*/
   rc = yEXEC_find_my_eterm (getpid (), &(MY.my_eterm));
   DEBUG_PROG   yLOG_value    ("eterm"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG   yLOG_value    ("my_eterm"  , MY.my_eterm);
   /*---(get my winid)-------------------*/
   rc = RUN_by_eterm (MY.my_eterm, &(MY.my_winid), MY.my_cback, MY.my_cfore, NULL);
   DEBUG_PROG   yLOG_value    ("winid"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG   yLOG_value    ("my_winid"  , MY.my_winid);
   DEBUG_PROG   yLOG_info     ("my_cback"  , MY.my_cback);
   DEBUG_PROG   yLOG_info     ("my_cfore"  , MY.my_cfore);
   /*---(get my desktop)-----------------*/
   rc = yX11_desk_whoami  (&(MY.my_desk), NULL, NULL, NULL, NULL, NULL);
   DEBUG_PROG   yLOG_value    ("whoami"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG   yLOG_value    ("my_desk"   , MY.my_desk);
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
PROG__actions           (char a_action)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =    0;
   long        x_winid     =    0;
   /*---(dispatch actions)---------------*/
   switch (a_action) {
   case ACT_IDENTIFY : /*······ new window ······*/
      rc = BASE_eterm_identify ('y');
      break;
   case ACT_CLOSE    : /*······ win closes ······*/
      /* alias of "exit" calls "ySHELL_exit" which calls "theia --close" */
      break;
   case ACT_UPDATE   : /*····· pure update ······*/
      /* happens automatically just by passing though */
      break;
   case ACT_RESET    : /*····· reset hints ······*/
      break;
   case ACT_SPIN     : /*····· spin colors ······*/
      rc = BASE_spin ();
      break;
   case ACT_GOTO     : /*····· goto window ······*/
      rc = RUN_by_hint   (MY.my_rhint, &x_winid, NULL, NULL, NULL, NULL);
      rc = yX11_win_goto (x_winid);
      break;
   }
   /*---(complete)-----------------------*/
   return rc;
}

char
PROG__colors            (char a_back [LEN_SHORT], char a_fore [LEN_SHORT])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_ch        =    0;
   int         l           =    0;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(set back)-----------------------*/
   DEBUG_PROG   yLOG_info    ("a_back"    , a_back);
   x_ch = a_back [0];
   --rce;  if (x_ch == '\0' || x_ch == '·') {
      DEBUG_PROG   yLOG_note    ("defaulted, nothing to do");
   } else {
      DEBUG_PROG   yLOG_note    ("requested change to background colors");
      rc = BACK_set (a_back, NULL);
      DEBUG_PROG   yLOG_value   ("BACK_set"  , rc);
      if (rc < 0) {
         DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      ystrlcpy (MY.my_cback, a_back, LEN_SHORT);
      RUN_add_colors ('y', MY.my_eterm, a_back, NULL);
   }
   /*---(set fore)-----------------------*/
   DEBUG_PROG   yLOG_info    ("a_fore"    , a_fore);
   x_ch = a_fore [0];
   --rce;  if (x_ch == '\0' || x_ch == '·') {
      DEBUG_PROG   yLOG_note    ("defaulted, nothing to do");
   } else {
      DEBUG_PROG   yLOG_note    ("requested change to foreground colors");
      rc = FORE_set (a_fore);
      DEBUG_PROG   yLOG_value   ("FORE_set"  , rc);
      if (rc < 0) {
         DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      ystrlcpy (MY.my_cfore, a_fore, LEN_SHORT);
      RUN_add_colors ('y', MY.my_eterm, NULL, a_fore);
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
PROG__reports           (char a_report)
{
   switch (a_report) {
   case 'q' : /*······· quarter ········*/
      RPTG_quarter (MY.my_cfore);
      break;
   case 'b' : /*····· backgrounds ······*/
      BACK_report  ('y');
      break;
   case 'f' : /*····· foregrounds ······*/
      FORE_report  ('y');
      break;
   case 'r' : /*······· run-time ·······*/
      RUN_report   ('y');
      break;
   }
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
   /*---(check actions)------------------*/
   rc = PROG__actions (MY.my_action);
   DEBUG_PROG   yLOG_value    ("action"    , rc);
   --rce;  if (rc <  0) {
      PROG_shutdown  ();
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check colors)-------------------*/
   rc = PROG__colors  (MY.my_rback, MY.my_rfore);
   DEBUG_PROG   yLOG_value    ("colors"    , rc);
   --rce;  if (rc <  0) {
      PROG_shutdown  ();
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check reports)------------------*/
   rc = PROG__reports (MY.my_report);
   DEBUG_PROG   yLOG_value    ("report"    , rc);
   --rce;  if (rc <  0) {
      PROG_shutdown  ();
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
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
   /*---(export)-------------------------*/
   EXIM_write ('y');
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
   llong       x_msec      =    0;
   /*---(shutdown)--------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(log start time)-----------------*/
   x_msec = yENV_mend ();
   DEBUG_PROG   yLOG_char     ("runtime"   , MY.my_runtime);
   if (MY.my_runtime == 'y')  printf ("runtime in msec = %lld\n", x_msec);
   DEBUG_PROG   yLOG_ullong   ("x_msec"    , x_msec);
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


static void      o___END_OF_CODE_____________o (void) {;}
/*============================[[    en-code    ]]============================*/
