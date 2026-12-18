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
   MY.my_winid    = -1;
   MY.my_eterm    = -1;
   MY.my_action   = '·';
   MY.my_report   = '·';
   ystrlcpy (MY.my_back, "", LEN_SHORT);
   ystrlcpy (MY.my_fore, "", LEN_SHORT);
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit     (__FUNCTION__);
   return 0;
}

char
PROG__eterm_close       (void)
{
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
      /*---(reporting)-------------------*/
      if      (strcmp (a, "--identify") == 0)    { BASE_eterm_identify ('y');  exit (0); }
      /*> else if (strcmp (a, "--close"   ) == 0)    MY.my_identify = 'x';            <*/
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
      /*> else if (strcmp (a, "--spin"    ) == 0)    MY.my_back = '*';               <*/
      else if (strcmp (a, "--export"  ) == 0)    MY.my_report = 'x';
      /*> else if (strcmp (a, "--update"  ) == 0)    MY.my_here   = 'u';              <*/
      /*> else if (strcmp (a, "--pager"   ) == 0)    MY.my_report = 'p';              <*/
      /*> else if (strcmp (a, "--1st"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  0; }   <* 
       *> else if (strcmp (a, "--2nd"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  1; }   <* 
       *> else if (strcmp (a, "--3rd"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  2; }   <* 
       *> else if (strcmp (a, "--4th"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  3; }   <* 
       *> else if (strcmp (a, "--5th"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  4; }   <* 
       *> else if (strcmp (a, "--6th"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  5; }   <* 
       *> else if (strcmp (a, "--7th"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  6; }   <* 
       *> else if (strcmp (a, "--8th"     ) == 0)  { MY.my_report = 'p'; MY.my_desk   =  7; }   <*/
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
      /*> else if (x_len == 1 && a [0] >= 'a' && a [0] <= 'z') strcpy (MY.my_back, a);   <* 
       *> else if (x_len == 2 && strchr ("abcdefghijklmnopqrstuvwxyz", a [0]) != 0 &&    <* 
       *>       strchr ("[-+]", a [1]) != NULL)                                          <* 
       *>    ystrlcpy (MY.my_back, a, LEN_SHORT);                                        <*/
      /*---(foreground)------------------*/
      /*> else if (x_len == 2 && strchr ("0123456789abcdef", a [0]) != 0 &&           <* 
       *>       strchr ("0123456789abcdef", a [1]) != 0)                              <* 
       *>    ystrlcpy (MY.my_fore, a, LEN_SHORT);                                     <*/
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
   DEBUG_ARGS   yLOG_info   ("back_req"  , MY.my_back);
   DEBUG_ARGS   yLOG_info   ("fore_req"  , MY.my_fore);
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
   /*> if (MY.my_identify == 'y') {                                                                         <* 
    *>    printf ("identifying\n");                                                                         <* 
    *>    system ("wmctrl -l -G | grep \"Eterm 0.9.7\" | grep \"0    0    .... 20  \" > /tmp/theia.txt");   <* 
    *>    c = yENV_lines (x_file);                                                                          <* 
    *>    if (c > 0)  f = fopen (x_file, "rt");                                                             <* 
    *>    if (f != NULL) {                                                                                  <* 
    *>       printf ("theia --identify\n");                                                                 <* 
    *>       printf ("   found %d lines\n", c);;                                                            <* 
    *>       fgets (x_recd, LEN_RECD, f);                                                                   <* 
    *>       rc = fclose (f);                                                                               <* 
    *>       l = strlen (x_recd);                                                                           <* 
    *>       if (l > 1 && x_recd [l - 1] == '\n')  x_recd [--l] = '\0';                                     <* 
    *>       printf ("   returned å%sæ\n", x_recd);                                                         <* 
    *>       if (l > 0) {                                                                                   <* 
    *>          sprintf (x_ref, "%-10.10s", x_recd);                                                        <* 
    *>          printf ("   window   å%sæ\n", x_ref);                                                       <* 
    *>          sprintf (t, "%-4.4s", x_recd + 24);                                                         <* 
    *>          printf ("   width    å%sæ\n", t);                                                           <* 
    *>          c  = atoi (t);                                                                              <* 
    *>          if (c >= 592 && c <= 742) {                                                                 <* 
    *>             sprintf (MY.my_back, "%c", (c - 592) / 6 + 'a');                                     <* 
    *>             printf ("   back      %s¦", MY.my_back);                                            <* 
    *>          }                                                                                           <* 
    *>          if (strcmp (MY.my_back, "z") == 0) {                                                    <* 
    *>             rc = EXIM_read  ('y');                                                                   <* 
    *>             printf ("read %d\n", rc);                                                                <* 
    *>             DEBUG_PROG   yLOG_value   ("read"      , rc);                                            <* 
    *>             n  = RUN_by_sticky (x_ref);                                                              <* 
    *>             printf ("sticky %d\n", n);                                                               <* 
    *>             DEBUG_PROG   yLOG_value   ("n"         , n);                                             <* 
    *>             if (n >= 0) {                                                                            <* 
    *>                DEBUG_PROG   yLOG_note    ("already exists");                                         <* 
    *>                DEBUG_PROG   yLOG_exit    (__FUNCTION__);                                             <* 
    *>                return 1;                                                                             <* 
    *>             }                                                                                        <* 
    *>             RUN_reinit ();                                                                           <* 
    *>             strcpy (MY.my_back, "k");                                                            <* 
    *>             sprintf (x_recd, "wmctrl -i -r %s -e 0,350,720,709,30  2>&1 > /dev/null", x_ref);        <* 
    *>             system (x_recd);                                                                         <* 
    *>             sprintf (x_recd, "wmctrl -i -r %s -b add,sticky        2>&1 > /dev/null", x_ref);        <* 
    *>             system (x_recd);                                                                         <* 
    *>             sprintf (x_recd, "wmctrl -i -r %s -b add,above         2>&1 > /dev/null", x_ref);        <* 
    *>             printf ("system window\n");                                                              <* 
    *>          } else {                                                                                    <* 
    *>             sprintf (x_recd, "wmctrl -i -r %s -e 0,150,100,529,383 2>&1 > /dev/null", x_ref);        <* 
    *>          }                                                                                           <* 
    *>          system (x_recd);                                                                            <* 
    *>       }                                                                                              <* 
    *>    }                                                                                                 <* 
    *>    ystrlcpy (MY.my_fore, "95", LEN_SHORT);                                                       <* 
    *> }                                                                                                    <*/
   /*> if (MY.my_identify == 'x') {                                                             <* 
    *>    DEBUG_PROG   yLOG_note    ("updating after close of eterm window");                   <* 
    *>    rc = EXIM_read  ('y');                                                                <* 
    *>    rc = yEXEC_find_my_eterm (getpid (), &(MY.my_eterm));                                 <* 
    *>    DEBUG_PROG   yLOG_value    ("my_eterm"  , rc);                                        <* 
    *>    --rce;  if (rc < 0) {                                                                 <* 
    *>       DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);                                    <* 
    *>       return rce;                                                                        <* 
    *>    }                                                                                     <* 
    *>    DEBUG_PROG   yLOG_value    ("eterm"     , MY.my_eterm);                               <* 
    *>    rc = RUN_by_eterm (MY.my_eterm, NULL, NULL, NULL, NULL);                              <* 
    *>    DEBUG_PROG   yLOG_value    ("by_eterm"  , rc);                                        <* 
    *>    --rce;  if (rc < 0) {                                                                 <* 
    *>       DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);                                    <* 
    *>       return rce;                                                                        <* 
    *>    }                                                                                     <* 
    *>    n = rc;                                                                               <* 
    *>    rc = RUN_clear  (n);                                                                  <* 
    *>    /+> rc = RUN_gather ();                                                         <+/   <* 
    *>    rc = EXIM_write ('y');                                                                <* 
    *>    DEBUG_PROG   yLOG_exit    (__FUNCTION__);                                             <* 
    *>    return 1;                                                                             <* 
    *> }                                                                                        <*/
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
   /*---(get my eterm)-------------------*/
   /*> rc = yEXEC_find_my_eterm (getpid (), &(MY.my_eterm));                          <* 
    *> DEBUG_PROG   yLOG_value    ("my_eterm"  , rc);                                 <* 
    *> --rce;  if (rc < 0) {                                                          <* 
    *>    DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);                             <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <*/
   /*> DEBUG_PROG   yLOG_value    ("eterm"     , MY.my_eterm);                        <*/
   /*---(get my winid)-------------------*/
   /*> rc = RUN_by_eterm (MY.my_eterm, &(MY.my_winid), NULL, NULL, NULL);             <* 
    *> DEBUG_PROG   yLOG_value    ("by_eterm"  , rc);                                 <* 
    *> --rce;  if (rc < 0) {                                                          <* 
    *>    DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);                             <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <*/
   /*> n = rc;                                                                        <*/
   /*> yX11_win_whoami (&(MY.my_winid), &(MY.my_desk), NULL, NULL, NULL, NULL);       <*/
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
PROG__actions           (char a_action)
{
   switch (a_action) {
   case 'i' : /*······ new window ······*/
      break;
   case 'x' : /*······ win closes ······*/
      break;
   case 'u' : /*····· pure update ······*/
      break;
   case 'z' : /*···· update sizing ·····*/
      break;
   case 'm' : /*··· update locations ···*/
      break;
   case 'r' : /*····· reset hints ······*/
      break;
   }
   return 0;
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
      break;
   case 'b' : /*····· backgrounds ······*/
      break;
   case 'f' : /*····· foregrounds ······*/
      break;
   case 'r' : /*······· run-time ·······*/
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
   rc = PROG__colors  (MY.my_back, MY.my_fore);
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
   /*---(run)----------------------------*/
   /*> DEBUG_PROG   yLOG_char     ("report"    , MY.my_report);                       <*/
   /*> switch (MY.my_report) {                                                        <* 
    *> case  '·' : break;                                                             <* 
    *> case  '!' : REPORT_quarter ("95");      break;                                 <* 
    *> case  'b' : BACK_report ("(stdout)");              break;                      <* 
    *> }                                                                              <*/
   /*> if (strcmp (MY.my_shortcut, "") != 0) {                                        <* 
    *>    DEBUG_PROG   yLOG_note     ("running a goto");                              <* 
    *>    DEBUG_PROG   yLOG_info     ("shortcut"  , MY.my_shortcut);                  <* 
    *>    n = RUN_by_purpose (MY.my_shortcut, NULL, NULL, NULL, NULL, NULL);          <* 
    *>    DEBUG_PROG   yLOG_value    ("n"         , n);                               <* 
    *>    if (n >= 0) {                                                               <* 
    *>       DEBUG_PROG   yLOG_value    ("r_winid"   , G_runs [n].ru_winid);          <* 
    *>       rc = yX11_win_goto (G_runs [n].ru_winid);                                <* 
    *>       DEBUG_PROG   yLOG_value    ("goto"       , rc);                          <* 
    *>    }                                                                           <* 
    *> }                                                                              <*/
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
      if (strcmp (MY.my_back, "·") != NULL || strcmp (MY.my_fore, "·") != NULL) {
         n = RUN_by_eterm (MY.my_eterm, NULL, NULL, NULL, NULL);
         if (strcmp (MY.my_back, "·") != NULL) {
            m = BACK_by_abbr  (MY.my_back, NULL, NULL, NULL, NULL, NULL);
            ystrlcpy (G_runs [n].ru_back, G_backs [m].bg_terse, LEN_TERSE);
         }
         if (strcmp (MY.my_fore, "·") != NULL) {
            m = FORE_by_abbr (MY.my_fore, 0, NULL, NULL, NULL, NULL, NULL);
            ystrlcpy (G_runs [n].ru_fore, G_fores [m].fg_abbr, LEN_TERSE);
         }
      }
   }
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


static void      o___END_OF_CODE_____________o (void) {;}
/*============================[[    en-code    ]]============================*/
