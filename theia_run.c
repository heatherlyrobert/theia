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
   yconv_hint  (i, "ll", NULL, G_runs [i].ru_hint);
   G_runs [i].ru_winid   =  0;
   ystrlcpy (G_runs [i].ru_hex    , "", LEN_LABEL);
   ystrlcpy (G_runs [i].ru_back   , "", LEN_TERSE);
   ystrlcpy (G_runs [i].ru_fore   , "", LEN_TERSE);
   /*---(yEXEC)----------*/
   G_runs [i].ru_eterm   =  0;
   G_runs [i].ru_use     =  0;
   G_runs [i].ru_lvl     =  0;
   ystrlcpy (G_runs [i].ru_tty    , "", LEN_LABEL);
   ystrlcpy (G_runs [i].ru_pubname, "", LEN_LABEL);
   ystrlcpy (G_runs [i].ru_cmdline, "", LEN_RECD);
   G_runs [i].ru_type    = '´';
   ystrlcpy (G_runs [i].ru_purpose, "", LEN_LABEL);
   /*---(yX11)-----------*/
   G_runs [i].ru_desk    =  0;
   G_runs [i].ru_left    =  0;
   G_runs [i].ru_topp    =  0;
   G_runs [i].ru_scrn    ='´';
   G_runs [i].ru_locn    ='´';
   G_runs [i].ru_wide    =  0;
   G_runs [i].ru_tall    =  0;
   G_runs [i].ru_size    ='´';
   ystrlcpy (G_runs [i].ru_title  , "", LEN_HUND);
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
   G_nrun  = 0;
   G_crun  = 0;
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

/*> char                                                                              <* 
 *> RUN_by_winid            (long a_winid)                                            <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                       <* 
 *>    char        rce         =  -10;                                                <* 
 *>    int         i           =    0;                                                <* 
 *>    /+---(find back)----------------------+/                                       <* 
 *>    --rce;  if (a_winid   == 0)  return rce;                                       <* 
 *>    G_crun    = 0;                                                                 <* 
 *>    for (i = 0; i < G_nrun; ++i) {                                                 <* 
 *>       if (G_runs  [i].ru_winid != a_winid)  continue;                             <* 
 *>       G_crun   = i;                                                               <* 
 *>       return i;                                                                   <* 
 *>    }                                                                              <* 
 *>    /+---(complete)-----------------------+/                                       <* 
 *>    return --rce;                                                                  <* 
 *> }                                                                                 <*/

/*> char                                                                              <* 
 *> RUN_by_terse            (cchar a_terse [LEN_LABEL])                               <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                       <* 
 *>    char        rce         =  -10;                                                <* 
 *>    int         i           =    0;                                                <* 
 *>    /+---(find back)----------------------+/                                       <* 
 *>    --rce;  if (a_terse == NULL)  return rce;                                      <* 
 *>    G_crun    = 0;                                                                 <* 
 *>    for (i = 0; i < G_nrun; ++i) {                                                 <* 
 *>       if (strcmp (G_runs  [i].ru_purpose, a_terse) != 0)  continue;               <* 
 *>       G_crun   = i;                                                               <* 
 *>       return i;                                                                   <* 
 *>    }                                                                              <* 
 *>    /+---(complete)-----------------------+/                                       <* 
 *>    return --rce;                                                                  <* 
 *> }                                                                                 <*/

/*> char                                                                              <* 
 *> RUN_by_hint             (cchar a_hint [LEN_TERSE])                                <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                       <* 
 *>    char        rce         =  -10;                                                <* 
 *>    int         i           =    0;                                                <* 
 *>    /+---(find back)----------------------+/                                       <* 
 *>    --rce;  if (a_hint == NULL)  return rce;                                       <* 
 *>    G_crun    = 0;                                                                 <* 
 *>    for (i = 0; i < G_nrun; ++i) {                                                 <* 
 *>       if (strcmp (G_runs  [i].ru_hint , a_hint ) != 0)  continue;                 <* 
 *>       G_crun   = i;                                                               <* 
 *>       return i;                                                                   <* 
 *>    }                                                                              <* 
 *>    /+---(complete)-----------------------+/                                       <* 
 *>    return --rce;                                                                  <* 
 *> }                                                                                 <*/

char
RUN_by_sticky           (char a_ref [LEN_LABEL])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         i           =    0;
   char        x_recd      [LEN_RECD]  = "";
   /*---(find back)----------------------*/
   printf ("G_nrun %d¦", G_nrun);
   for (i = 0; i < G_nrun; ++i) {
      printf ("reviewing %2d %-10.10X %2d¦", i, G_runs [i].ru_winid, G_runs [i].ru_desk);
      if (G_runs  [i].ru_desk  >=  0)  continue;
      if (G_runs  [i].ru_winid ==  0)  continue;
      printf ("FOUND\n");
      sprintf (x_recd, "wmctrl -i -c %s  2>&1 > /dev/null", a_ref);
      system (x_recd);
      sprintf (x_recd, "wmctrl -i -a 0x%-8.8x  2>&1 > /dev/null", G_runs [i].ru_winid);
      printf ("%s\n", x_recd);
      system (x_recd);
      return i;
   }
   /*---(complete)-----------------------*/
   return --rce;
}



/*====================------------------------------------====================*/
/*===----                      data existance                          ----===*/
/*====================------------------------------------====================*/
static void      o___EXISTANCE_______________o (void) {;}

/*> åhn  ---------winid hex------ bg---- fg   epid-- ---use pubname------------- cmdline---------------------------------   D left topp S L wide tall Z   title------------------------- T terse---------------  Ïæ   <*/
/*> å´·  ·············- ´········ ´····· ´·   ···562 ·····- ´··················· ´·······································   0 ···- ···- ´ ´ ···- ···- ´   ´····························· ´ ´···················  Ïæ   <*/

char
RUN_handler             (char a_match, char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_recd      [LEN_RECD]  = "";
   char        x_field     [LEN_LABEL] = "";
   char       *p           = NULL;
   char       *q           = "§";
   int         l           =    0;
   int         c           =    0;
   int         n           =    0;
   double      v           =  0.0;
   int         x_eterm     =    0;
   char        x_back      [LEN_TERSE] = "";
   char        x_fore      [LEN_TERSE] = "";
   char        x_hex       [LEN_LABEL] = "";
   long        x_ref       =    0;
   /*> char        x_stack     =   -1;                                                <*/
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
      ystrlcpy  (x_field, p, LEN_LABEL);
      ystrltrim (x_field, ySTR_BOTH, LEN_LABEL);
      l = strlen (x_field);
      DEBUG_CONF   yLOG_complex ("parse"     , "%d, %2då%sæ", c, l, x_field);
      switch (c) {
      case  0 :  /* eterm rpid           */
         if (l < 3)  { rc = --rce; break; }
         x_eterm = atoi (p);
         DEBUG_CONF   yLOG_value   ("x_eterm"   , x_eterm);
         if (x_eterm == 0)  { rc = --rce;  break; }
         rc = RUN_by_eterm (x_eterm, NULL, NULL, NULL, NULL);
         DEBUG_CONF   yLOG_value   ("by_eterm"  , rc);
         if (rc < 0 && a_match == 'y') {
            DEBUG_CONF   yLOG_note    ("does not match existing eterm, discard");
            rc = --rce;
            break;
         }
         if (rc >= 0) n = rc;
         rc = 0;
         break;
      case  1 :  /* background           */
         if (l != 6)  {
            if (strcmp (x_field, "·") == 0) {
               DEBUG_CONF   yLOG_note    ("default value");
               strcpy  (x_back, "");
            } else { rc = --rce; break; }
         } else {
            ystrlcpy  (x_back, x_field, LEN_TERSE);
         }
         DEBUG_CONF   yLOG_info    ("x_back"    , x_back);
         break;
      case  2 :  /* foreground           */
         if (l != 2)  {
            if (strcmp (x_field, "·") == 0) {
               DEBUG_CONF   yLOG_note    ("default value");
               strcpy  (x_fore, "");
            } else { rc = --rce; break; }
         } else {
            ystrlcpy  (x_fore, x_field, LEN_TERSE);
         }
         DEBUG_CONF   yLOG_info    ("x_fore"    , x_fore);
         break;
      case  3 :  /* window reference     */
         if (l == 0 || strcmp (x_field, "·") == 0) {
            DEBUG_CONF   yLOG_note    ("default value");
            break;
         } else if (x_field [0] == 'õ') {
            DEBUG_CONF   yLOG_note    ("hex value");
            ystrlcpy  (x_hex , x_field, LEN_LABEL);
            ystrldchg (x_hex , '0', '·', LEN_LABEL);
            if (x_hex [3] == '·')  x_hex [3] = '0';
            ystrldchg (x_field, '·', '0', LEN_LABEL);
            yconv_2hex (x_field, NULL, &v);
            x_ref = v;
         } else {
            DEBUG_CONF   yLOG_note    ("long value");
            x_ref = atoi (x_field);
         }
         /*> if (RUN_by_winid (G_runs [n].ru_winid, NULL, NULL, NULL, NULL) >= 0)  {                                 <* 
          *>    DEBUG_CONF   yLOG_note    ("reference already exists");               <* 
          *>    rc = --rce;                                                           <* 
          *>    break;                                                                <* 
          *> }                                                                        <*/
         DEBUG_CONF   yLOG_value   ("x_ref"     , x_ref);
         break;
         /*> case  4 :  /+ stacking order       +/                                       <* 
          *>    if (l == 0 || strcmp (x_field, "·") == 0) {                              <* 
          *>       DEBUG_CONF   yLOG_note    ("default value");                          <* 
          *>       break;                                                                <* 
          *>    }                                                                        <* 
          *>    x_stack = atoi (x_field);                                                <* 
          *>    DEBUG_CONF   yLOG_value   ("x_stack"   , x_stack);                       <* 
          *>    break;                                                                   <*/
         /*> case  5 :  /+ desktop              +/                                       <* 
          *>    if (l == 0 || strcmp (x_field, "·") == 0) {                              <* 
          *>       DEBUG_CONF   yLOG_note    ("default value");                          <* 
          *>       x_desk = 0;                                                           <* 
          *>       break;                                                                <* 
          *>    } else {                                                                 <* 
          *>       x_desk  = atoi (x_field);                                             <* 
          *>       if (x_desk < 0 || x_desk > 7)  x_desk = 0;                            <* 
          *>    }                                                                        <* 
          *>    DEBUG_CONF   yLOG_value   ("x_desk"    , x_desk);                        <* 
          *>    break;                                                                   <*/
      }
      if (rc < 0)  break;
      ++c;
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
   /*---(save out)--------------------*/
   x_exist = RUN_by_winid (x_ref, NULL, NULL, NULL, NULL);
   if (x_exist < 0) {
      G_runs [n].ru_eterm = x_eterm;
      DEBUG_CONF   yLOG_value   ("r_eterm"   , G_runs [n].ru_eterm);
      ystrlcpy  (G_runs [n].ru_back, x_back, LEN_TERSE);
      DEBUG_CONF   yLOG_info    ("r_back"    , G_runs [n].ru_back);
      ystrlcpy  (G_runs [n].ru_fore, x_fore, LEN_TERSE);
      DEBUG_CONF   yLOG_info    ("r_fore"    , G_runs [n].ru_fore);
      ystrlcpy  (G_runs [n].ru_hex , x_hex , LEN_LABEL);
      DEBUG_CONF   yLOG_info    ("r_hex"     , G_runs [n].ru_hex);
      G_runs [n].ru_winid = x_ref;
      DEBUG_CONF   yLOG_value   ("r_winid"   , G_runs [n].ru_winid);
      /*> G_runs [n].ru_stack = x_stack;                                              <*/
      /*> DEBUG_CONF   yLOG_value   ("r_stack"   , G_runs [n].ru_stack);              <*/
      G_runs [n].ru_desk  = x_desk;
      DEBUG_CONF   yLOG_value   ("r_desk"    , G_runs [n].ru_desk);
   }
   /*---(advance)---------------------*/
   if (n == G_nrun)  ++G_nrun;
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                      export/import                           ----===*/
/*====================------------------------------------====================*/
static void      o___EXIM____________________o (void) {;}

char
RUN_add_yexec           (int a_rpid, long a_winid, char a_tty [LEN_LABEL], char a_lvl, int a_use, char a_pubname [LEN_LABEL], char a_cmdline [LEN_RECD], char a_type, char a_purpose [LEN_LABEL])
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
   }
   /*---(or, add a new one)--------------*/
   else {
      DEBUG_CONF   yLOG_note    ("adding to end");
      c = G_nrun;
      G_runs [c].ru_eterm = a_rpid;
      ++G_nrun;
   }
   /*---(save data)----------------------*/
   G_runs [c].ru_winid   = a_winid;
   yconv_4hex (NULL, G_runs [c].ru_winid, LEN_LABEL, 'f', '2', G_runs [c].ru_hex);
   ystrldchg (G_runs [c].ru_hex, '0', '·', LEN_LABEL);
   if (G_runs [c].ru_hex [3] == '·')  G_runs [c].ru_hex [3] = '0';
   G_runs [c].ru_use     = a_use;
   if      (a_lvl < 0) G_runs [c].ru_lvl     = 0;
   else if (a_lvl > 9) G_runs [c].ru_lvl     = 9;
   else                G_runs [c].ru_lvl     = a_lvl;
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
      if (strcmp (G_runs [c].ru_back, "") == 0)  ystrlcpy (G_runs [c].ru_back, a_theia_bg, LEN_TERSE);
      else if (a_force == 'y')                   ystrlcpy (G_runs [c].ru_back, a_theia_bg, LEN_TERSE);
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
RUN_add_yx11            (int a_rpid, char a_desk, short a_left, short a_topp, char a_scrn, char a_locn, short a_wide, short a_tall, char a_size, char a_title [LEN_HUND])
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


char
RUN__read               (char a_unit, cchar a_name [LEN_PATH])
{
   /*---(locals)-----------+-----------+-*/
   FILE       *f           = NULL;          /* file handle for source file    */
   char        rce         = -10;           /* return code for errors         */
   char        rc          =   0;           /* generic return code            */
   char        x_recd      [LEN_RECD];
   int         x_len;
   int         x_lines     = 0;
   /*---(header)-------------------------*/
   DEBUG_FILE   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_FILE   yLOG_point   ("a_name"    , a_name);
   --rce;  if (a_name == NULL || a_name [0] == '\0') {
      DEBUG_FILE   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   DEBUG_FILE   yLOG_info    ("a_name"    , a_name);
   /*---(purge current)------------------*/
   DEBUG_FILE   yLOG_char    ("a_unit"    , a_unit);
   if (a_unit != 'Y') {
      DEBUG_FILE   yLOG_note    ("reinitializeing run");
      rc = RUN_reinit ();
      DEBUG_FILE   yLOG_value   ("purge"     , rc);
   }
   /*---(add all eterms)-----------------*/
   if (a_unit == '-') {
      /*> rc = yEXEC_data_filter (0, "Eterm", 0, RUN__add_eterm);                     <*/
      DEBUG_FILE   yLOG_value   ("filter"    , rc);
      --rce;  if (rc < 0)  {
         DEBUG_FILE   yLOG_exit    (__FUNCTION__);
         return rce;
      }
   }
   DEBUG_FILE   yLOG_value   ("found"     , G_nrun);
   /*---(defense)------------------------*/
   DEBUG_FILE   yLOG_point   ("a_name"    , a_name);
   --rce;  if (a_name == NULL) {
      DEBUG_FILE   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   DEBUG_FILE   yLOG_info    ("a_name"    , a_name);
   /*---(open file)----------------------*/
   f = fopen (a_name, "rt");
   DEBUG_FILE   yLOG_point   ("f"         , f);
   --rce;  if (f == NULL) {
      DEBUG_FILE   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*---(read terminal)------------------*/
   while (1) {
      /*---(get record)------------------*/
      fgets (x_recd, LEN_RECD, f);
      if (feof(f))                     break;
      ++x_lines;
      DEBUG_FILE   yLOG_value   ("LINE"      , x_lines);
      x_len = strlen (x_recd);
      if (x_len <= 0)                  continue;
      x_recd [--x_len] = '\0';
      /*---(filter non-scheme lines)-----*/
      if (x_len <= 0)                  continue;
      if (x_recd[0] == '#')            continue;
      if (x_recd[0] == ' ')            continue;
      if (x_recd[0] == '\0')           continue;
      /*---(handle the record)-----------*/
      if (a_unit != 'y')  rc = RUN_handler ('y', x_recd);
      else                rc = RUN_handler ('-', x_recd);
      /*---(done)------------------------*/
   }
   /*---(close file)---------------------*/
   rc = fclose (f);
   --rce;  if (rc != 0) {
      DEBUG_FILE   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_FILE   yLOG_exit    (__FUNCTION__);
   return 0;
}

char RUN_read   (cchar a_name [LEN_PATH]) { return RUN__read ('-', a_name); }

/*> char                                                                                                                                  <* 
 *> RUN__classify         (cchar a_title [LEN_HUND], cchar a_pubname [LEN_LABEL], cchar a_cmdline [LEN_RECD], cchar a_note [LEN_LABEL])   <* 
 *> {                                                                                                                                     <* 
 *>    char        x_type      =  '·';                                                                                                    <* 
 *>    char       *p           = NULL;                                                                                                    <* 
 *>    char        t           [LEN_HUND]  = "";                                                                                          <* 
 *>    int         l           =    0;                                                                                                    <* 
 *>    l = strlen (a_cmdline);                                                                                                            <* 
 *>    if (strcmp (a_pubname, "vi") == 0) {                                                                                               <* 
 *>       if (strncmp (a_cmdline, "vi -c call HBUF_on() -c call HTAG_on() " , 39) == 0) {                                                 <* 
 *>          if (strncmp (a_cmdline + 39, "master.unit ", 12) != 0) {                                                                     <* 
 *>             ystrlcpy (t, a_cmdline + 39, LEN_HUND);                                                                                   <* 
 *>             x_type = 'E';                                                                                                             <* 
 *>          } else {                                                                                                                     <* 
 *>             ystrlcpy (t, a_cmdline + 51, LEN_HUND);                                                                                   <* 
 *>             x_type = 'U';                                                                                                             <* 
 *>          }                                                                                                                            <* 
 *>          p = strchr (t, '.');                                                                                                         <* 
 *>          if (p != NULL)  p [0] = '\0';                                                                                                <* 
 *>          p = strchr (t, '_');                                                                                                         <* 
 *>          if (p != NULL)  p [0] = '\0';                                                                                                <* 
 *>       } else if (strcmp (a_cmdline + l - 5, ".ulog") == 0) {                                                                          <* 
 *>          ystrlcpy (t, a_cmdline + 30, LEN_HUND);                                                                                      <* 
 *>          p = strchr (t, '.');                                                                                                         <* 
 *>          if (p != NULL)  p [0] = '\0';                                                                                                <* 
 *>          p = strchr (t, '_');                                                                                                         <* 
 *>          if (p != NULL)  p [0] = '\0';                                                                                                <* 
 *>          x_type = 'L';                                                                                                                <* 
 *>       } else if (strncmp (a_cmdline, "vi ", 3) == 0) {                                                                                <* 
 *>          ystrlcpy (t, a_cmdline + 3, LEN_HUND);                                                                                       <* 
 *>          p = strchr (t, ' ');                                                                                                         <* 
 *>          if (p != NULL)  p [0] = '\0';                                                                                                <* 
 *>          x_type = 'V';                                                                                                                <* 
 *>       } else {                                                                                                                        <* 
 *>          x_type = 'v';                                                                                                                <* 
 *>       }                                                                                                                               <* 
 *>    }                                                                                                                                  <* 
 *>    else if (strcmp (a_pubname, "less") == 0) {                                                                                        <* 
 *>       if (strcmp (a_cmdline + l - 5, ".urun") == 0) {                                                                                 <* 
 *>          p = strrchr (a_cmdline, ' ');                                                                                                <* 
 *>          ystrlcpy (t, p + 1, LEN_HUND);                                                                                               <* 
 *>          p = strchr (t, '.');                                                                                                         <* 
 *>          if (p != NULL)  p [0] = '\0';                                                                                                <* 
 *>          p = strchr (t, '_');                                                                                                         <* 
 *>          if (p != NULL)  p [0] = '\0';                                                                                                <* 
 *>          x_type = 'R';                                                                                                                <* 
 *>       } else if (strcmp (a_cmdline, "/usr/bin/less") == 0) {                                                                          <* 
 *>          ystrlcpy (t, "man"      , LEN_HUND);                                                                                         <* 
 *>          x_type = 'm';                                                                                                                <* 
 *>       } else {                                                                                                                        <* 
 *>          ystrlcpy (t, "·········", LEN_HUND);                                                                                         <* 
 *>          x_type = 'l';                                                                                                                <* 
 *>       }                                                                                                                               <* 
 *>    }                                                                                                                                  <* 
 *>    else if (strcmp (a_pubname, "theia") == 0) {                                                                                       <* 
 *>       ystrlcpy (t, "´·´·´·´·´", LEN_HUND);                                                                                            <* 
 *>       x_type = 'Ï';                                                                                                                   <* 
 *>    }                                                                                                                                  <* 
 *>    else {                                                                                                                             <* 
 *>       ystrlcpy (t, a_pubname, LEN_HUND);                                                                                              <* 
 *>       x_type = '-';                                                                                                                   <* 
 *>    }                                                                                                                                  <* 
 *>    /+---(save-back)----------------+/                                                                                                 <* 
 *>    if (x_type == 'U')  ystrlcat (t, "_unit", LEN_LABEL);                                                                              <* 
 *>    if (x_type == 'R')  ystrlcat (t, "_urun", LEN_LABEL);                                                                              <* 
 *>    if (x_type == 'L')  ystrlcat (t, "_ulog", LEN_LABEL);                                                                              <* 
 *>    ystrlcpy (a_note, t, LEN_LABEL);                                                                                                   <* 
 *>    /+---(return)-------------------+/                                                                                                 <* 
 *>    return x_type;                                                                                                                     <* 
 *> }                                                                                                                                     <*/

char
RUN__stacking         (char a_unit)
{
   /*> /+---(locals)-----------+-----+-----+-+/                                                                                  <* 
    *> char        rce         =  -10;                                                                                           <* 
    *> char        rc          =    0;                                                                                           <* 
    *> FILE       *f           = NULL;                                                                                           <* 
    *> char        x_recd      [LEN_RECD]  = "";                                                                                 <* 
    *> char        t           [LEN_LABEL] = "";                                                                                 <* 
    *> int         c           =    0;                                                                                           <* 
    *> int         l           =    0;                                                                                           <* 
    *> char       *p           = NULL;                                                                                           <* 
    *> char       *q           = ", ";                                                                                           <* 
    *> char       *r           = NULL;                                                                                           <* 
    *> double      v           =  0.0;                                                                                           <* 
    *> char        n           =    0;                                                                                           <* 
    *> /+---(header)-------------------------+/                                                                                  <* 
    *> DEBUG_FILE   yLOG_enter   (__FUNCTION__);                                                                                 <* 
    *> /+---(generate data)------------------+/                                                                                  <* 
    *> if (a_unit != 'y')  rc = system ("xprop -root | grep \"_NET_CLIENT_LIST_STACKING(WINDOW):\" > /tmp/yX11_stacking.txt");   <* 
    *> /+---(open)---------------------------+/                                                                                  <* 
    *> f = fopen ("/tmp/yX11_stacking.txt", "rt");                                                                               <* 
    *> DEBUG_FILE   yLOG_point   ("fopen"     , f);                                                                              <* 
    *> --rce;  if (f == NULL) {                                                                                                  <* 
    *>    DEBUG_FILE   yLOG_exitr   (__FUNCTION__, rce);                                                                         <* 
    *>    return rce;                                                                                                            <* 
    *> }                                                                                                                         <* 
    *> /+---(prepare)------------------------+/                                                                                  <* 
    *> c = 0;                                                                                                                    <* 
    *> fgets (x_recd, LEN_RECD, f);                                                                                              <* 
    *> l = strlen (x_recd);                                                                                                      <* 
    *> if (x_recd [l - 1] == '\n')  x_recd [--l] = '\0';                                                                         <* 
    *> p = strtok_r (x_recd + 47, ", ", &r);                                                                                     <* 
    *> /+---(read and inventory)-------------+/                                                                                  <* 
    *> while (p != NULL) {                                                                                                       <* 
    *>    /+---(handle)----------------------+/                                                                                  <* 
    *>    l = strlen (p);                                                                                                        <* 
    *>    DEBUG_FILE   yLOG_complex ("p"         , "%2d %2då%sæ", c, l, p);                                                      <* 
    *>    yconv_2hex (p, NULL, &v);                                                                                                      <* 
    *>    DEBUG_FILE   yLOG_value   ("v"         , v);                                                                           <* 
    *>    n = RUN_by_winid (v, NULL, NULL, NULL, NULL);                                                                                                    <* 
    *>    if (n >= 0)  G_runs [n].ru_stack = c;                                                                                     <* 
    *>    /+---(next)------------------------+/                                                                                  <* 
    *>    ++c;                                                                                                                   <* 
    *>    p = strtok_r (NULL, ", ", &r);                                                                                         <* 
    *>    /+---(done)------------------------+/                                                                                  <* 
    *> }                                                                                                                         <* 
    *> /+---(close)--------------------------+/                                                                                  <* 
    *> rc = fclose (f);                                                                                                          <* 
    *> DEBUG_FILE   yLOG_value   ("fclose"    , rc);                                                                             <* 
    *> --rce;  if (rc < 0) {                                                                                                     <* 
    *>    DEBUG_FILE   yLOG_exitr   (__FUNCTION__, rce);                                                                         <* 
    *>    return rce;                                                                                                            <* 
    *> }                                                                                                                         <* 
    *> /+---(complete)-----------------------+/                                                                                  <* 
    *> DEBUG_FILE   yLOG_exit    (__FUNCTION__);                                                                                 <* 
    *> return 0;                                                                                                                 <*/
}

char
RUN_gather            (void)
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_desk, x_type, x_curr, x_size, x_locn, x_scrn;
   long        x_id        =    0;
   char        x_title     [LEN_FULL]  = "";
   short       x_left, x_topp, x_wide, x_tall;
   int         x_eterm;
   char        x_pubname   [LEN_LABEL] = "";
   char        x_cmdline   [LEN_RECD]  = "";
   int         x_lvl       =    0;
   int         x_use       =    0;
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_FILE   yLOG_enter   (__FUNCTION__);
   /*---(using process)------------------*/
   for (i = 0; i < G_nrun; ++i) {
      rc = yEXEC_find_eterm_use (G_runs [i].ru_eterm, &x_lvl, &x_use, G_runs [i].ru_pubname, G_runs [i].ru_cmdline);
      G_runs [i].ru_use = x_use;
      if (G_runs [i].ru_winid == 0) {
         if (G_runs [i].ru_eterm == MY.my_eterm)  G_runs [i].ru_winid = MY.my_winid;
      }
   }
   /*---(update data)--------------------*/
   rc = yX11_reset ();
   /*---(walk windows)-------------------*/
   rc = yX11_win_by_cursor (YDLST_HEAD, &x_id, &x_desk, x_title, &x_type, &x_curr, &x_left, &x_topp, &x_scrn, &x_locn, &x_wide, &x_tall, &x_size);
   while (rc >= 0) {
      /*> printf ("  %1d  %-100.100s  %c %c  %4d %4d %c %c %4d %4d %c\n", x_desk, x_title, x_type, x_curr, x_left, x_topp, x_scrn, x_locn, x_wide, x_tall, x_size);   <*/
      i = RUN_by_winid (x_id, NULL, NULL, NULL, NULL);
      if (i >= 0) {
         G_runs [i].ru_desk = x_desk;
         ystrlcpy (G_runs [i].ru_title, x_title, LEN_HUND);
         G_runs [i].ru_left = x_left;
         G_runs [i].ru_topp = x_topp;
         G_runs [i].ru_scrn = x_scrn;
         G_runs [i].ru_locn = x_locn;
         G_runs [i].ru_wide = x_wide;
         G_runs [i].ru_tall = x_tall;
         G_runs [i].ru_size = x_size;
      }
      rc = yX11_win_by_cursor (YDLST_NEXT, &x_id, &x_desk, x_title, &x_type, &x_curr, &x_left, &x_topp, &x_scrn, &x_locn, &x_wide, &x_tall, &x_size);
   }
   /*---(stacking order)-----------------*/
   rc = RUN__stacking ('-');
   /*---(classify)-----------------------*/
   for (i = 0; i < G_nrun; ++i) {
      /*> G_runs [i].ru_type = RUN__classify (G_runs [i].ru_title, G_runs [i].ru_pubname, G_runs [i].ru_cmdline, G_runs [i].ru_purpose);   <*/
   }
   /*---(complete)-----------------------*/
   DEBUG_FILE   yLOG_exit    (__FUNCTION__);
   return 0;
}

char*
RUN__entry              (char a_type, int n)
{
   /*---(locals)-----------+-----+-----+-*/
   char        x_temp      [LEN_HALF]  = "";
   /*---(theia)------------+-----+-----+-*/
   char        x_hint      [LEN_SHORT] = "";
   char        x_winid     [LEN_LABEL] = "";
   char        x_hex       [LEN_TERSE] = "";
   char        x_back      [LEN_TERSE] = "";
   char        x_fore      [LEN_SHORT] = "";
   /*---(yEXEC)------------+-----+-----+-*/
   char        x_eterm     [LEN_TERSE] = "";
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
   if (n <  -2)        return "(underflow)";
   if (n >= G_nrun)    return "(n/a)";
   if (n >= MAX_RUN)   return "(overflow)";
   /*---(helpers)------------------------*/
   if (n == -2) {
      if (a_type == '-')  return "hn  ---------winid hex------ bg---- fg   epid-- ---use L tty------------ pubname------------- cmdline--------------------------------- T purpose-------------   D left topp S L wide tall Z title-------------------------  Ï";
      else                return "hn § ---------winid § hex------ § bg---- § fg § epid-- § ---use § L § tty------------ § pubname------------- § cmdline--------------------------------- § T § purpose------------- § D § left § topp § S § L § wide § tall § Z § title------------------------- § ";
   }
   if (n == -1) {
      if (a_type == '-')  return "´·  ·············- ´········ ´····· ´·   ·····- ·····- ´··················· ´······································· ´ ´···················   ´ ···- ···- ´ ´ ···- ···- ´ ´·····························  Ï";
      else                return "´· § ·············- § ´········ § ´····· § ´· § ·····- § ·····- § ´··················· § ´······································· § ´ § ´··················· § ´ § ···- § ···- § ´ § ´ § ···- § ···- § ´ § ´····························· § ";
   }
   /*---(theia master)-------------------*/
   ystrlcpy (x_hint , yconv_pad_direct  (G_runs  [n].ru_hint   ,  2, '‡', '.', '*'), LEN_TERSE);
   ystrlcpy (x_winid, yconv_padn_direct (G_runs  [n].ru_winid  , 14, '†', '.', '*'), LEN_LABEL);
   ystrlcpy (x_hex  , yconv_pad_direct  (G_runs  [n].ru_hex    ,  9, '‡', '.', '*'), LEN_TERSE);
   ystrlcpy (x_back , yconv_pad_direct  (G_runs  [n].ru_back   ,  6, '‡', '.', '*'), LEN_TERSE);
   ystrlcpy (x_fore , yconv_pad_direct  (G_runs  [n].ru_fore   ,  2, '‡', '.', '*'), LEN_SHORT);
   if (a_type == '-')  sprintf (x_temp, "%-2.2s  %-14.14s %-9.9s %-6.6s %-2.2s   ", x_hint, x_winid, x_hex, x_back, x_fore);
   else                sprintf (x_temp, "%-2.2s § %-14.14s § %-9.9s § %-6.6s § %-2.2s § ", x_hint, x_winid, x_hex, x_back, x_fore);
   ystrlcpy (G_print, x_temp, LEN_HALF);
   /*---(yEXEC)--------------------------*/
   ystrlcpy (x_eterm, yconv_4direct     (G_runs  [n].ru_eterm  , 0.0, 6, '†', 'i', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_use  , yconv_4direct     (G_runs  [n].ru_use    , 0.0, 6, '†', 'i', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_tty  , yconv_pad_direct  (G_runs  [n].ru_tty    , 15, '‡', '.', '*'), LEN_LABEL);
   ystrlcpy (x_pub  , yconv_pad_direct  (G_runs  [n].ru_pubname, 20, '‡', '.', '*'), LEN_DESC);
   ystrlcpy (x_cmd  , yconv_pad_direct  (G_runs  [n].ru_cmdline, 40, '‡', '.', '*'), LEN_DESC);
   ystrlcpy (x_terse, yconv_pad_direct  (G_runs  [n].ru_purpose, 20, '‡', '.', '*'), LEN_DESC);
   if (a_type == '-')  sprintf (x_temp, "%-6.6s %-6.6s %d %-15.15s %-20.20s %-40.40s %c %20.20s   ", x_eterm, x_use, G_runs [n].ru_lvl, x_tty, x_pub, x_cmd, G_runs [n].ru_type, x_terse);
   else                sprintf (x_temp, "%-6.6s § %-6.6s § %d § %-15.15s § %-20.20s § %-40.40s § ", x_eterm, x_use, G_runs [n].ru_lvl, x_tty, x_pub, x_cmd, G_runs [n].ru_type, x_terse);
   ystrlcat (G_print, x_temp, LEN_HALF);
   /*---(yX11)---------------------------*/
   ystrlcpy (x_left , yconv_4direct     (G_runs  [n].ru_left   , 0.0, 4, '†', 'i', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_topp , yconv_4direct     (G_runs  [n].ru_topp   , 0.0, 4, '†', 'i', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_wide , yconv_4direct     (G_runs  [n].ru_wide   , 0.0, 4, '†', 'i', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_tall , yconv_4direct     (G_runs  [n].ru_tall   , 0.0, 4, '†', 'i', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_title, yconv_pad_direct  (G_runs  [n].ru_title  , 30, '‡', '.', '*'), LEN_DESC);
   if (a_type == '-')  sprintf (x_temp, "%1d %-4.4s %-4.4s %c %c %-4.4s %-4.4s %c %-30.30s  Ï", G_runs [n].ru_desk, x_left, x_topp, G_runs [n].ru_scrn, G_runs [n].ru_locn, x_wide, x_tall, G_runs [n].ru_size, x_title);
   else                sprintf (x_temp, "%1d § %-4.4s § %-4.4s § %c § %c § %-4.4s § %-4.4s § %c § %-30.30s § ", G_runs [n].ru_desk, x_left, x_topp, G_runs [n].ru_scrn, G_runs [n].ru_locn, x_wide, x_tall, G_runs [n].ru_size, x_title);
   ystrlcat (G_print, x_temp, LEN_HALF);
   /*---(complete)-----------------------*/
   return G_print;
}

char*  RUN_titles   (void)   { return RUN__entry ('-', -2); }
char*  RUN_empty    (void)   { return RUN__entry ('-', -1); }
char*  RUN_entry    (int n)  { return RUN__entry ('-',  n); }

char
RUN_write             (cchar a_name [LEN_PATH])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   FILE       *f           = NULL;
   int         i           =    0;
   char        x_heart     [LEN_HUND]  = "";
   char        t           [LEN_LABEL] = "";
   char        s           [LEN_LABEL] = "";
   /*---(header)-------------------------*/
   DEBUG_FILE   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_FILE   yLOG_point   ("a_name"    , a_name);
   --rce;  if (a_name == NULL) {
      DEBUG_FILE   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   DEBUG_FILE   yLOG_info    ("a_name"    , a_name);
   /*---(heartbeat)----------------------*/
   yEXEC_heartbeat (getpid (), 0, NULL, NULL, x_heart);
   /*---(open file)----------------------*/
   f = fopen (a_name, "wt");
   DEBUG_FILE   yLOG_point   ("f"         , f);
   --rce;  if (f == NULL) {
      DEBUG_FILE   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*---(file header)--------------------*/
   fprintf (f, "#!/usr/local/bin/theia\n");
   fprintf (f, "##   %s %s\n", P_NAMESAKE, P_HERITAGE);
   fprintf (f, "##   last update on å%sæ\n", x_heart);
   fprintf (f, "\n");
   /*---(read terminal)------------------*/
   for (i = 0; i < G_nrun; ++i) {
      if (i % 5 == 0)  fprintf (f, "#-epid  -back-  fg  ---ref---  st  dt  ---title--------------------------------------------------------------------------------------------  t  ---terse------------  left  topp  s  l  wide  tall  z \n");
      if (G_runs [i].ru_winid == 0)  strcpy (t, "·");
      else {
         yconv_4hex (NULL, G_runs [i].ru_winid, LEN_LABEL, 'x', '4', t);
         ystrldchg (t, '0', '·', LEN_LABEL);
         if (t [3] == '·')  t [3] = '0';
      }
      /*> if (G_runs [i].ru_stack == -1)  strcpy (s, " ·");                           <* 
       *> else                         sprintf (s, "%2d", G_runs [i].ru_stack);       <*/
      fprintf (f, "%-6d  %-6.6s  %-2.2s  %-9.9s  %-2.2s  %2d  %-100.100s  %c  %-20.20s  %4d  %4d  %c  %c  %4d  %4d  %c  %6d  %-10.10s  %s \n",
            G_runs [i].ru_eterm, G_runs [i].ru_back , G_runs [i].ru_fore , t,
            s               , G_runs [i].ru_desk , G_runs [i].ru_title, G_runs [i].ru_type , G_runs [i].ru_purpose,
            G_runs [i].ru_left , G_runs [i].ru_topp , G_runs [i].ru_scrn , G_runs [i].ru_locn ,
            G_runs [i].ru_wide , G_runs [i].ru_tall , G_runs [i].ru_size ,
            G_runs [i].ru_use  , G_runs [i].ru_pubname, G_runs [i].ru_cmdline);
   }
   /*---(file footer)--------------------*/
   fprintf (f, "\n");
   fprintf (f, "## end-of-file.  %d lines.  done, finito, completare, whimper [Ï´···\n", i);
   /*---(close file)---------------------*/
   fflush (f);
   rc = fclose (f);
   --rce;  if (rc != 0) {
      DEBUG_FILE   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*> sync ();                                                                       <*/
   /*---(complete)-----------------------*/
   DEBUG_FILE   yLOG_exit    (__FUNCTION__);
   /*---(complete)-----------------------*/
   return 0;
}



/*====================------------------------------------====================*/
/*===----                      unit test accessor                      ----===*/
/*====================------------------------------------====================*/
static void      o___UNITTEST________________o (void) {;}

char
RUN__unit_force         (int a_eterm, char a_hint [LEN_SHORT], char a_back [LEN_TERSE], char a_fore [LEN_TERSE], char a_hex [LEN_TERSE], char a_terse [LEN_LABEL])
{
   double      v           =  0.0;
   G_runs [G_nrun].ru_eterm = a_eterm;
   ystrlcpy  (G_runs [G_nrun].ru_hint , a_hint , LEN_SHORT);
   ystrlcpy  (G_runs [G_nrun].ru_back , a_back , LEN_TERSE);
   ystrlcpy  (G_runs [G_nrun].ru_fore , a_fore , LEN_TERSE);
   ystrlcpy  (G_runs [G_nrun].ru_hex  , a_hex  , LEN_TERSE);
   ystrldchg (G_runs [G_nrun].ru_hex, '0', '·' , LEN_TERSE);
   yconv_2hex (a_hex, NULL, &v);
   G_runs [G_nrun].ru_winid = v;
   ystrlcpy  (G_runs [G_nrun].ru_purpose, a_terse, LEN_LABEL);
   ++G_nrun;
   return 0;
}

char*            /*--> unit test accessor ------------------------------*/
RUN__unit               (char *a_question, int n)
{
   /*---(locals)-----------+-----------+-*/
   int         c           =    0;
   char        t           [LEN_LABEL] = "";
   /*---(prepare)------------------------*/
   ystrlcpy  (unit_answer, "RUN              : question not understood", LEN_HUND);
   /*---(crontab name)-------------------*/
   if      (strcmp (a_question, "count"   )        == 0) {
      snprintf (unit_answer, LEN_HUND, "RUN count        : %d", G_nrun);
   }
   else if (strcmp (a_question, "entry"   )        == 0) {
      /*> if (G_runs [n].ru_stack >= 0)  sprintf (t, "%2d", G_runs [n].ru_stack);     <* 
       *> else                          strcpy  (t, " ·");                            <*/
      snprintf (unit_answer, LEN_HUND, "RUN entry   (%2d) : %-6d  %-2.2s  %-6.6s  %-2.2s  %-9.9s  %-2.2s  %-12.12s  %ld", n, G_runs [n].ru_eterm, G_runs [n].ru_hint, G_runs [n].ru_back, G_runs [n].ru_fore, G_runs [n].ru_hex, t, G_runs [n].ru_purpose, G_runs [n].ru_winid);
   }
   /*---(complete)-----------------------*/
   return unit_answer;
}


