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



tRUN   G_runs      [MAX_RUN];
int    G_nrun      =    0;
int    G_crun      =    0;
int    G_next      =   -1;
char   G_prev      [LEN_SHORT] = "";



/*====================------------------------------------====================*/
/*===----                      program level                           ----===*/
/*====================------------------------------------====================*/
static void      o___PROGRAM_________________o (void) {;}

char
RUN_clear               (int i)
{
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_senter  (__FUNCTION__);
   DEBUG_CONF   yLOG_sint    (i);
   /*---(theia master)---*/
   ystrlcpy (G_runs [i].ru_hint   , "", LEN_SHORT);
   G_runs [i].ru_winid     =  0;
   ystrlcpy (G_runs [i].ru_hex    , "", LEN_LABEL);
   ystrlcpy (G_runs [i].ru_back   , "", LEN_TERSE);
   ystrlcpy (G_runs [i].ru_fore   , "", LEN_TERSE);
   /*---(yEXEC)----------*/
   G_runs [i].ru_eterm     =  0;
   G_runs [i].ru_bash      =  0;
   G_runs [i].ru_use       =  0;
   G_runs [i].ru_lvl       =  0;
   ystrlcpy (G_runs [i].ru_tty    , "", LEN_LABEL);
   ystrlcpy (G_runs [i].ru_pubname, "", LEN_LABEL);
   ystrlcpy (G_runs [i].ru_cmdline, "", LEN_RECD);
   G_runs [i].ru_type    = '´';
   ystrlcpy (G_runs [i].ru_purpose, "", LEN_LABEL);
   /*---(yX11)-----------*/
   G_runs [i].ru_desk      =  0;
   G_runs [i].ru_left      =  0;
   G_runs [i].ru_topp      =  0;
   G_runs [i].ru_scrn      ='´';
   G_runs [i].ru_locn      ='´';
   G_runs [i].ru_wide      =  0;
   G_runs [i].ru_tall      =  0;
   G_runs [i].ru_size      ='´';
   ystrlcpy (G_runs [i].ru_title  , "", LEN_HUND);
   /*---(internal)-------*/
   G_runs [i].ru_imported  ='´';
   G_runs [i].ru_verified  ='´';
   /*---(done)-----------*/
   DEBUG_CONF   yLOG_sexit   (__FUNCTION__);
   return 0;
}

char
RUN__purge              (void)
{
   /*---(locals)-----------+-----+-----+-*/
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(clear table)--------------------*/
   for (i = 0; i < MAX_RUN; ++i)    RUN_clear (i);
   G_nrun  =    0;
   G_crun  =    0;
   G_next  =   -1;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return 0;
}

char RUN_init   (void)  {  return RUN__purge ();  }
char RUN_reinit (void)  {  return RUN__purge ();  }
char RUN_wrap   (void)  {  return RUN__purge ();  }



/*====================------------------------------------====================*/
/*===----                        data searching                        ----===*/
/*====================------------------------------------====================*/
static void      o___SEARCH__________________o (void) {;}

short RUN_count  (void)  { return G_nrun; }

short
RUN__search             (char a_type, char a_dir, int a_eterm, long a_winid, char a_purpose [LEN_LABEL], char a_hint [LEN_TERSE], long *r_winid, char r_back [LEN_TERSE], char r_fore [LEN_SHORT], int *r_eterm, char d_entry [LEN_HALF])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         i           =    0;
   char        c           =   -1;
   /*---(default)------------------------*/
   if (r_winid != NULL)  *r_winid = 0;
   if (r_back  != NULL)  strcpy (r_back, "");
   if (r_fore  != NULL)  strcpy (r_fore , "");
   if (r_eterm != NULL)  *r_eterm = 0;
   if (d_entry != NULL)  strcpy (d_entry, "");
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(quick-out)----------------------*/
   DEBUG_CONF    yLOG_value   ("G_nrun"    , G_nrun);
   --rce;  if (G_nrun == 0) {
      if (d_entry != NULL) strcpy (d_entry, "(empty)");
      DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(defense)------------------------*/
   DEBUG_CONF    yLOG_char    ("a_type"    , a_type);
   --rce;  if (a_type == 't' && a_purpose == NULL) {
      DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (a_type == 'h' && a_hint    == NULL) {
      DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(by cursor)----------------------*/
   --rce;  if (a_type == '>') {
      DEBUG_CONF    yLOG_char    ("a_dir"     , a_dir);
      c = G_crun;
      DEBUG_CONF    yLOG_value   ("c"         , c);
      --rce;  switch (a_dir) {
      case YDLST_HEAD  : case YDLST_DHEAD :
         DEBUG_CONF    yLOG_note    ("go to head");
         c = 0;            break;
      case YDLST_PREV  : case YDLST_DPREV :
         DEBUG_CONF    yLOG_note    ("go to next");
         --c;              break;
      case YDLST_CURR  : case YDLST_DCURR :
         DEBUG_CONF    yLOG_note    ("stay at current");
         break;
      case YDLST_NEXT  : case YDLST_DNEXT :
         DEBUG_CONF    yLOG_note    ("go to prev");
         ++c;              break;
      case YDLST_TAIL  : case YDLST_DTAIL :
         DEBUG_CONF    yLOG_note    ("go to tail");
         c = G_nrun - 1;  break;
      }
      DEBUG_CONF    yLOG_value   ("c"         , c);
      /*---(check limits)----------------*/
      if (c < 0) {
         DEBUG_CONF    yLOG_note    ("attempted to go before head");
         if (d_entry != NULL) strcpy (d_entry, "(underrun)");
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      if (c >= MAX_RUN) {
         DEBUG_CONF    yLOG_note    ("attempted to go after max");
         if (d_entry != NULL) strcpy (d_entry, "(overrun)");
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      if (c >= G_nrun) {
         DEBUG_CONF    yLOG_note    ("attempted to go after tail");
         if (d_entry != NULL) strcpy (d_entry, "(n/a)");
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      /*---(done)------------------------*/
   }
   /*---(by specifics)-------------------*/
   else if (a_type != 0 && strchr ("ewph", a_type) != NULL) {
      for (i = 0; i < G_nrun; ++i) {
         if (a_type == 'e' && G_runs [i].ru_eterm != a_eterm)                  continue;
         if (a_type == 'w' && G_runs [i].ru_winid != a_winid)                  continue;
         if (a_type == 'p' && strcmp (G_runs [i].ru_purpose, a_purpose) != 0)  continue;
         if (a_type == 'h' && strcmp (G_runs [i].ru_hint   , a_hint ) != 0)    continue;
         c  = i;
         break;
      }
      DEBUG_CONF    yLOG_value   ("c"         , c);
      --rce;  if (c == -1) {
         if (d_entry != NULL) strcpy (d_entry, "(n/a)");
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(trouble)------------------------*/
   else {
      DEBUG_CONF    yLOG_note    ("no viable search type provided");
      DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save position)------------------*/
   G_crun  = c;
   /*---(save-back)-------------------*/
   if (r_winid != NULL)  *r_winid = G_runs [c].ru_winid;
   if (r_back  != NULL)  ystrlcpy (r_back , G_runs  [c].ru_back , LEN_TERSE);
   if (r_fore  != NULL)  ystrlcpy (r_fore , G_runs  [c].ru_fore , LEN_SHORT);
   if (r_eterm != NULL)  *r_eterm = G_runs [c].ru_eterm;
   if (d_entry != NULL)  ystrlcpy (d_entry, RUN_entry (c)     , LEN_HALF);
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return c;
}

short
RUN_by_cursor           (char a_dir, long *r_winid, char r_back [LEN_TERSE], char r_fore [LEN_SHORT], int *r_eterm, char d_entry [LEN_HALF])
{
   return RUN__search ('>', a_dir, -1, -1, NULL, NULL, r_winid, r_back, r_fore, r_eterm, d_entry);
}

char*
RUN_by_cursor_direct    (char a_dir)
{
   RUN__search ('>', a_dir, -1, -1, NULL, NULL, NULL, NULL, NULL, NULL, G_print);
   return G_print;
}

short
RUN_by_eterm            (int a_eterm, long *r_winid, char r_back [LEN_TERSE], char r_fore [LEN_SHORT], char d_entry [LEN_HALF])
{
   return RUN__search ('e', -1, a_eterm, -1, NULL, NULL, r_winid, r_back, r_fore, NULL, d_entry);
}

short
RUN_by_winid            (long a_winid, char r_back [LEN_TERSE], char r_fore [LEN_SHORT], int *r_eterm, char d_entry [LEN_HALF])
{
   return RUN__search ('w', -1, -1, a_winid, NULL, NULL, NULL, r_back, r_fore, r_eterm, d_entry);
}

short
RUN_by_purpose          (char a_purpose [LEN_LABEL], long *r_winid, char r_back [LEN_TERSE], char r_fore [LEN_SHORT], int *r_eterm, char d_entry [LEN_HALF])
{
   return RUN__search ('p', -1, -1, -1, a_purpose, NULL, r_winid, r_back, r_fore, r_eterm, d_entry);
}

short
RUN_by_hint             (char a_hint [LEN_SHORT], long *r_winid, char r_back [LEN_TERSE], char r_fore [LEN_SHORT], int *r_eterm, char d_entry [LEN_HALF])
{
   return RUN__search ('h', -1, -1, NULL, NULL, a_hint, r_winid, r_back, r_fore, r_eterm, d_entry);
}



/*====================------------------------------------====================*/
/*===----                    creating a new run                        ----===*/
/*====================------------------------------------====================*/
static void      o___CREATE__________________o (void) {;}

char
RUN_add_from_exim       (char a_hint [LEN_SHORT], long a_winid, char a_hex [LEN_TERSE], char a_back [LEN_TERSE], char a_fore [LEN_SHORT], int a_rpid)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   short       c           =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(look for existing)--------------*/
   DEBUG_CONF   yLOG_value   ("a_rpid"    , a_rpid);
   c = RUN_by_eterm (a_rpid, NULL, NULL, NULL, NULL);
   DEBUG_CONF   yLOG_value   ("c"         , c);
   if (c >= 0) {
      DEBUG_CONF   yLOG_note    ("already exists");
      rc = 0;
   } else {
      DEBUG_CONF   yLOG_note    ("new eterm entry");
      c = G_nrun;
      rc = 1;
   }
   /*---(save out)--------------------*/
   ystrlcpy  (G_runs [c].ru_hint, a_hint, LEN_SHORT);
   DEBUG_CONF   yLOG_info    ("ru_hint"   , G_runs [c].ru_hint);
   G_runs [c].ru_winid = a_winid;
   DEBUG_CONF   yLOG_value   ("ru_winid"  , G_runs [c].ru_winid);
   ystrlcpy  (G_runs [c].ru_hex , a_hex , LEN_TERSE);
   DEBUG_CONF   yLOG_info    ("ru_hex"    , G_runs [c].ru_hex);
   ystrlcpy  (G_runs [c].ru_back, a_back, LEN_TERSE);
   DEBUG_CONF   yLOG_info    ("ru_back"   , G_runs [c].ru_back);
   ystrlcpy  (G_runs [c].ru_fore, a_fore, LEN_SHORT);
   DEBUG_CONF   yLOG_info    ("ru_fore"   , G_runs [c].ru_fore);
   G_runs [c].ru_eterm = a_rpid;
   DEBUG_CONF   yLOG_value   ("ru_eterm"  , G_runs [c].ru_eterm);
   /*---(mark imported)---------------*/
   G_runs [c].ru_imported = '°';
   /*---(advance)---------------------*/
   if (c == G_nrun)  ++G_nrun;
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return rc;
}

char
RUN_add_eterm           (int a_rpid)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   short       c           =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(look for existing)--------------*/
   DEBUG_CONF   yLOG_value   ("a_rpid"    , a_rpid);
   c = RUN_by_eterm (a_rpid, NULL, NULL, NULL, NULL);
   DEBUG_CONF   yLOG_value   ("c"         , c);
   if (c >= 0) {
      DEBUG_CONF   yLOG_note    ("already exists");
      rc = 0;
   }
   /*---(or, add a new one)--------------*/
   else {
      DEBUG_CONF   yLOG_note    ("adding to end");
      rc = 1;
      c = G_nrun;
      yconv_hint  (++G_next, "ll", NULL, G_runs [c].ru_hint);
      G_runs [c].ru_eterm = a_rpid;
      ++G_nrun;
   }
   /*---(mark as real)-------------------*/
   G_runs [c].ru_verified  ='°';
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return rc;
}

char
RUN_add_yexec           (int a_rpid, long a_winid, char a_tty [LEN_LABEL], int a_bash, char a_lvl, int a_use, char a_pubname [LEN_LABEL], char a_cmdline [LEN_RECD], char a_type, char a_purpose [LEN_LABEL])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   short       c           =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(look for existing)--------------*/
   DEBUG_CONF   yLOG_value   ("a_rpid"    , a_rpid);
   c = RUN_by_eterm (a_rpid, NULL, NULL, NULL, NULL);
   DEBUG_CONF   yLOG_value   ("c"         , c);
   if (c <  0) {
      DEBUG_CONF   yLOG_note    ("does not exist");
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save winid)---------------------*/
   if (G_runs [c].ru_winid == 0) {
      G_runs [c].ru_winid   = a_winid;
      yconv_4hex (NULL, G_runs [c].ru_winid, LEN_LABEL, 'f', '2', G_runs [c].ru_hex);
      ystrldchg (G_runs [c].ru_hex, '0', '·', LEN_LABEL);
      if (G_runs [c].ru_hex [3] == '·')  G_runs [c].ru_hex [3] = '0';
   }
   /*---(save uses)----------------------*/
   G_runs [c].ru_bash    = a_bash;
   if      (a_lvl < 0) G_runs [c].ru_lvl     = 0;
   else if (a_lvl > 9) G_runs [c].ru_lvl     = 9;
   else                G_runs [c].ru_lvl     = a_lvl;
   G_runs [c].ru_use     = a_use;
   /*---(save extras)--------------------*/
   if (a_tty     != NULL)  ystrlcpy (G_runs [c].ru_tty    , a_tty    , LEN_LABEL);
   if (a_pubname != NULL)  ystrlcpy (G_runs [c].ru_pubname, a_pubname, LEN_LABEL);
   if (a_cmdline != NULL)  ystrlcpy (G_runs [c].ru_cmdline, a_cmdline, LEN_RECD);
   G_runs [c].ru_type    = a_type;
   if (a_purpose != NULL)  ystrlcpy (G_runs [c].ru_purpose, a_purpose, LEN_LABEL);
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
RUN_add_colors          (char a_force, int a_rpid, char a_theia_bg [LEN_TERSE], char a_theia_fg [LEN_SHORT])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   short       c           =    0;
   int         l           =    0;
   char        x_terse     [LEN_TERSE] = "";
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(look for existing)--------------*/
   DEBUG_CONF   yLOG_value   ("a_rpid"    , a_rpid);
   c = RUN_by_eterm (a_rpid, NULL, NULL, NULL, NULL);
   DEBUG_CONF   yLOG_value   ("c"         , c);
   /*---(quick out)----------------------*/
   --rce;  if (c < 0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save data)----------------------*/
   if (a_theia_bg != NULL && a_theia_bg [0] != '\0') {
      l = strlen (a_theia_bg);
      DEBUG_CONF   yLOG_value   ("l"         , l);
      if (l <= 2)  rc = BACK_by_abbr (a_theia_bg, x_terse, NULL, NULL, NULL, NULL);
      else         ystrlcpy (x_terse, a_theia_bg, LEN_TERSE);
      if (strcmp (G_runs [c].ru_back, "") == 0)  ystrlcpy (G_runs [c].ru_back, x_terse   , LEN_TERSE);
      else if (a_force == 'y')                   ystrlcpy (G_runs [c].ru_back, x_terse   , LEN_TERSE);
   }
   if (a_theia_fg != NULL && a_theia_fg [0] != '\0') {
      if (strcmp (G_runs [c].ru_fore, "") == 0)  ystrlcpy (G_runs [c].ru_fore, a_theia_fg, LEN_SHORT);
      else if (a_force == 'y')                   ystrlcpy (G_runs [c].ru_fore, a_theia_fg, LEN_SHORT);
   }
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
RUN_add_yx11            (long a_winid, char a_desk, short a_left, short a_topp, char a_scrn, char a_locn, short a_wide, short a_tall, char a_size, char a_title [LEN_HUND])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   short       c           =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(look for existing)--------------*/
   DEBUG_CONF   yLOG_value   ("a_winid"   , a_winid);
   c = RUN_by_winid (a_winid, NULL, NULL, NULL, NULL);
   DEBUG_CONF   yLOG_value   ("c"         , c);
   /*---(quick out)----------------------*/
   --rce;  if (c < 0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save data)----------------------*/
   G_runs [c].ru_desk = a_desk;
   G_runs [c].ru_left = a_left;
   G_runs [c].ru_topp = a_topp;
   G_runs [c].ru_scrn = a_scrn;
   G_runs [c].ru_locn = a_locn;
   G_runs [c].ru_wide = a_wide;
   G_runs [c].ru_tall = a_tall;
   G_runs [c].ru_size = a_size;
   if (a_title != NULL)  ystrlcpy (G_runs [c].ru_title, a_title, LEN_HUND);
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                     exim support                             ----===*/
/*====================------------------------------------====================*/
static void      o___EXIM____________________o (void) {;}

char RUN_max_hint_reset      (void) {  G_next = -1; }

char 
RUN_max_hint_set        (char a_hint [LEN_SHORT])
{
   char        rc          =    0;
   rc = yconv_unhint  (a_hint, "ll", &G_next);
   if (rc < 0)  G_next = -1;
   return 0;
}

char*
RUN_max_hint_get        (void)
{
   if (G_next < 0)  strcpy (G_print, "--");
   else             yconv_hint  (G_next, "ll", NULL, G_print);
   return G_print;
}

char  RUN_prev_clear  (void)                    { return ystrlcpy (G_prev, ""    , LEN_SHORT); }
char  RUN_prev_set    (char a_prev [LEN_SHORT]) { return ystrlcpy (G_prev, a_prev, LEN_SHORT); }
char* RUN_prev_get    (void)                    { return G_prev; }



/*====================------------------------------------====================*/
/*===----                   output formatting                          ----===*/
/*====================------------------------------------====================*/
static void      o___DEBUGGING_______________o (void) {;}

char*
RUN__entry              (char a_type, int n)
{
   /*---(locals)-----------+-----+-----+-*/
   char        x_temp      [LEN_HALF]  = "";
   char        x_fil       =  '.';
   char        x_format    [LEN_HUND]  = "";
   /*---(theia)------------+-----+-----+-*/
   char        x_hint      [LEN_SHORT] = "";
   char        x_winid     [LEN_LABEL] = "";
   char        x_hex       [LEN_TERSE] = "";
   char        x_back      [LEN_TERSE] = "";
   char        x_fore      [LEN_SHORT] = "";
   /*---(yEXEC)------------+-----+-----+-*/
   char        x_eterm     [LEN_TERSE] = "";
   char        x_bash      [LEN_TERSE] = "";
   char        x_use       [LEN_TERSE] = "";
   char        x_tty       [LEN_LABEL] = "";
   char        x_pub       [LEN_DESC]  = "";
   char        x_cmd       [LEN_DESC]  = "";
   /*---(yX11)-------------+-----+-----+-*/
   char        x_left      [LEN_SHORT] = "";
   char        x_topp      [LEN_SHORT] = "";
   char        x_wide      [LEN_SHORT] = "";
   char        x_tall      [LEN_SHORT] = "";
   char        x_title     [LEN_DESC]  = "";
   char        x_terse     [LEN_DESC]  = "";
   /*---(defenses)-----------------------*/
   if (n <  -3)        return "(underflow)";
   if (n >= G_nrun)    return "(n/a)";
   if (n >= MAX_RUN)   return "(overflow)";
   /*---(helpers)------------------------*/
   if (n <  -1) {
      if (a_type == '-')  ystrlcpy (G_print, "hn  ---------winid hex------ bg---- fg I   V epid-- --bash ---use L tty------------ pubname------------- cmdline--------------------------------- T purpose-------------   D left topp S L wide tall Z title-------------------------  Ï", LEN_HALF);
      else                ystrlcpy (G_print, "hn § ---------winid § hex------ § bg---- § fg § I § V § epid-- § --bash § ---use § L § tty------------ § pubname------------- § cmdline--------------------------------- § T § purpose------------- § D § left § topp § S § L § wide § tall § Z § title------------------------- § ", LEN_HALF);
      if (n == -2)  G_print [0] = G_print [1] = '#';
      if (a_type == 'F')  ystrldchg (G_print, '§', '', LEN_HALF);
      return G_print;
   }
   if (n == -1) {
      if (a_type == '-')  ystrlcpy (G_print, "´·  ·············- ´········ ´····· ´· ´   ´ ·····- ·····- ·····- ´ ´·············· ´··················· ´······································· ´ ´···················   ´ ···- ···- ´ ´ ···- ···- ´ ´·····························  Ï", LEN_HALF);
      else                ystrlcpy (G_print, "´· § ·············- § ´········ § ´····· § ´· § ´ § ´ § ·····- § ·····- § ·····- § ´ § ´·············· § ´··················· § ´······································· § ´ § ´··················· § ´ § ···- § ···- § ´ § ´ § ···- § ···- § ´ § ´····························· § ", LEN_HALF);
      if (a_type == 'F')  ystrldchg (G_print, '§', '', LEN_HALF);
      return G_print;
   }
   /*---(theia master)-------------------*/
   ystrlcpy (x_hint , yconv_pad_direct  (G_runs  [n].ru_hint   ,  2, '‡', '.', '*'), LEN_TERSE);
   ystrlcpy (x_winid, yconv_padn_direct (G_runs  [n].ru_winid  , 14, '†', '.', '*'), LEN_LABEL);
   ystrlcpy (x_hex  , yconv_pad_direct  (G_runs  [n].ru_hex    ,  9, '‡', '.', '*'), LEN_TERSE);
   ystrlcpy (x_back , yconv_pad_direct  (G_runs  [n].ru_back   ,  6, '‡', '.', '*'), LEN_TERSE);
   ystrlcpy (x_fore , yconv_pad_direct  (G_runs  [n].ru_fore   ,  2, '‡', '.', '*'), LEN_SHORT);
   if (a_type == '-')  ystrlcpy (x_format, "%-2.2s  %-14.14s %-9.9s %-6.6s %-2.2s %c   "         , LEN_HUND);
   else                ystrlcpy (x_format, "%-2.2s § %-14.14s § %-9.9s § %-6.6s § %-2.2s § %c § ", LEN_HUND);
   sprintf  (x_temp, x_format, x_hint, x_winid, x_hex, x_back, x_fore, G_runs [n].ru_imported);
   ystrlcpy (G_print, x_temp, LEN_HALF);
   /*---(yEXEC)--------------------------*/
   ystrlcpy (x_eterm, yconv_4direct     (G_runs  [n].ru_eterm  , 0.0, 6, '†', 'i', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_bash , yconv_4direct     (G_runs  [n].ru_bash   , 0.0, 6, '†', 'i', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_use  , yconv_4direct     (G_runs  [n].ru_use    , 0.0, 6, '†', 'i', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_tty  , yconv_pad_direct  (G_runs  [n].ru_tty    , 15, '‡', '.', '*'), LEN_LABEL);
   ystrlcpy (x_pub  , yconv_pad_direct  (G_runs  [n].ru_pubname, 20, '‡', '.', '*'), LEN_DESC);
   ystrlcpy (x_cmd  , yconv_pad_direct  (G_runs  [n].ru_cmdline, 40, '‡', '.', '*'), LEN_DESC);
   ystrlcpy (x_terse, yconv_pad_direct  (G_runs  [n].ru_purpose, 20, '‡', '.', '*'), LEN_DESC);
   if (a_type == '-')  ystrlcpy (x_format, "%c %-6.6s %-6.6s %-6.6s %d %-15.15s %-20.20s %-40.40s %c %-20.20s   " , LEN_HUND);
   else                ystrlcpy (x_format, "%c § %-6.6s § %-6.6s § %-6.6s § %d § %-15.15s § %-20.20s § %-40.40s § %c § %-20.20s § ", LEN_HUND);
   sprintf  (x_temp, x_format, G_runs [n].ru_verified, x_eterm, x_bash, x_use, G_runs [n].ru_lvl, x_tty, x_pub, x_cmd, G_runs [n].ru_type, x_terse);
   ystrlcat (G_print, x_temp, LEN_HALF);
   /*---(yX11)---------------------------*/
   ystrlcpy (x_left , yconv_4direct     (G_runs  [n].ru_left   , 0.0, 4, '†', 'i', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_topp , yconv_4direct     (G_runs  [n].ru_topp   , 0.0, 4, '†', 'i', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_wide , yconv_4direct     (G_runs  [n].ru_wide   , 0.0, 4, '†', 'i', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_tall , yconv_4direct     (G_runs  [n].ru_tall   , 0.0, 4, '†', 'i', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_title, yconv_pad_direct  (G_runs  [n].ru_title  , 30, '‡', '.', '*'), LEN_DESC);
   if (a_type == '-')  ystrlcpy (x_format, "%1d %-4.4s %-4.4s %c %c %-4.4s %-4.4s %c %-30.30s  Ï"                , LEN_HUND);
   else                ystrlcpy (x_format, "%1d § %-4.4s § %-4.4s § %c § %c § %-4.4s § %-4.4s § %c § %-30.30s § ", LEN_HUND);
   sprintf  (x_temp, x_format, G_runs [n].ru_desk, x_left, x_topp, G_runs [n].ru_scrn, G_runs [n].ru_locn, x_wide, x_tall, G_runs [n].ru_size, x_title);
   ystrlcat (G_print, x_temp, LEN_HALF);
   /*---(check for real file)------------*/
   if (a_type == 'F')  ystrldchg (G_print, '§', '', LEN_HALF);
   /*---(complete)-----------------------*/
   return G_print;
}

char*  RUN_titles   (void)   { return RUN__entry ('-', -2); }
char*  RUN_empty    (void)   { return RUN__entry ('-', -1); }
char*  RUN_entry    (int n)  { return RUN__entry ('-',  n); }



/*====================------------------------------------====================*/
/*===----                      reporting/output                        ----===*/
/*====================------------------------------------====================*/
static void      o___OUTPUT__________________o (void) {;}

char*
RUN__entry_short        (int n)
{
   /*---(locals)-----------+-----+-----+-*/
   char        x_hint      [LEN_SHORT] = "";
   char        x_back      [LEN_TERSE] = "";
   char        x_terse     [LEN_LABEL] = "";
   char        x_title     [LEN_DESC]  = "";
   /*---(defenses)-----------------------*/
   if (n <  -3)        return "(underflow)";
   if (n >= G_nrun)    return "(n/a)";
   if (n >= MAX_RUN)   return "(overflow)";
   /*---(helpers)------------------------*/
   if (n == -3)   return "hn  D  S  Z  back--  T  purpose--------  title----------------------------------------";
   if (n == -2)   return "##  D  S  Z  back--  T  purpose--------  title----------------------------------------";
   if (n == -1)   return "´-  ´  ´  ´  ´·····  ´  ´··············  ´············································";
   /*---(format numbers)-----------------*/
   ystrlcpy (x_hint , yconv_pad_direct  (G_runs  [n].ru_hint   ,  2, '‡', '.', '*'), LEN_TERSE);
   ystrlcpy (x_back , yconv_pad_direct  (G_runs  [n].ru_back   ,  6, '‡', '.', '*'), LEN_TERSE);
   ystrlcpy (x_terse, yconv_pad_direct  (G_runs  [n].ru_purpose, 15, '‡', '.', '*'), LEN_LABEL);
   ystrlcpy (x_title, yconv_pad_direct  (G_runs  [n].ru_title  , 45, '‡', '.', '*'), LEN_DESC);
   /*---(print output)-------------------*/
   sprintf  (G_print, "%-2.2s  %d  %c  %c  %-6.6s  %c  %-15.15s  %-45.45s",
         x_hint, G_runs [n].ru_desk, G_runs [n].ru_scrn, G_runs [n].ru_size,
         x_back, G_runs [n].ru_type, x_terse, x_title);
   /*---(complete)-----------------------*/
   return G_print;
}

char
RUN_report              (char a_real)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_file      [LEN_HUND]  = "";
   FILE       *f           = NULL;
   int         i           =    0;
   /*> int         c           =    0;                                                <*/
   char       *x_title     = "inventory of eterm windows for quick-use";
   /*> char        x_labels    [LEN_HUND]  = "";                                      <*/
   /*> char        x_sizing    [LEN_HUND]  = "";                                      <*/
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(set file)-----------------------*/
   DEBUG_PROG   yLOG_char    ("a_real"    , a_real);
   if (a_real == 'y')  strcpy (x_file, THEIA_OUTPUT);
   else                strcpy (x_file, THEIA_UOUTPUT);
   DEBUG_PROG   yLOG_info    ("x_file"    , x_file);
   /*---(open report)--------------------*/
   rc = yENV_open (x_file, "", 'w', &f);
   DEBUG_PROG   yLOG_value   ("open"      , rc);
   --rce;  if (rc < 0 || f == NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(header)-------------------------*/
   /*> ystrlcpy (x_labels, RUN__entry_short (-3), LEN_HUND);                          <* 
    *> ystrlcpy (x_sizing, RUN__entry_short (-1), LEN_HUND);                          <* 
    *> rc = BASE_header (x_file, x_title, x_labels, x_sizing, NULL, &f);              <* 
    *> DEBUG_PROG   yLOG_value   ("header"    , rc);                                  <* 
    *> --rce;  if (rc < 0 || f == NULL) {                                             <* 
    *>    DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);                              <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <*/
   /*---(inventory)----------------------*/
   fprintf (f, "\n%s\n", RUN__entry_short (-2));
   for (i = 0; i < G_nrun; ++i) {
      if (i % 3 == 0)  fprintf (f, "\n");
      fprintf (f, "%s\n", RUN__entry_short (i));
      /*> ++c;                                                                        <*/
   }
   fprintf (f, "\n");
   /*---(close)--------------------------*/
   rc = yENV_close (&f);
   DEBUG_PROG   yLOG_value   ("close"     , rc);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(footer)-------------------------*/
   /*> rc = BASE_footer  (c, G_nrun, &f);                                             <* 
    *> DEBUG_PROG   yLOG_value   ("footer"    , rc);                                  <* 
    *> --rce;  if (rc < 0 || f != NULL) {                                             <* 
    *>    DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);                              <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <*/
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}



static void      o___END_OF_CODE_____________o (void) {;}
/*============================[[    en-code    ]]============================*/
