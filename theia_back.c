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





/*
 *  getting background change results
 *
 *  escape sequence that sets title bar to a status line...
 *     # printf "\e]2;testing\a"       ## unblocks/clears the title
 *     # printf "\e[9n"                ## sets the status title
 *
 *     title  åeterm-0.9.7:  Transparent  -  100% shading  -  0x007733 tint maskæ
 *     -- i am not sure if spacing of data is constant
 *     -- destroys/overwrites any existing title data
 *
 *
 *
 *
 */

tBACK  G_backs     [MAX_BACK];
int    G_nback     =    0;
int    G_cback     =    0;



/*====================------------------------------------====================*/
/*===----                         program level                        ----===*/
/*====================------------------------------------====================*/
static void      o___PROGRAM_________________o (void) {;}

char
BACK__purge             (void)
{
   /*---(locals)-----------+-----+-----+-*/
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_senter  (__FUNCTION__);
   /*---(clear table)--------------------*/
   for (i = 0; i < MAX_BACK; ++i)  {
      ystrlcpy (G_backs [i].bg_abbr , "·", LEN_TERSE);
      ystrlcpy (G_backs [i].bg_terse, "·", LEN_TERSE);
      ystrlcpy (G_backs [i].bg_name , "·", LEN_LABEL);
      ystrlcpy (G_backs [i].bg_hex  , "·", LEN_TERSE);
      G_backs [i].bg_value     =   0;
   }
   /*---(clear globals)------------------*/
   G_nback = 0;
   G_cback = 0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_sexit   (__FUNCTION__);
   return 0;
}

char BACK_init   (void)  {  return BACK__purge ();  }
char BACK_wrap   (void)  {  return BACK__purge ();  }

char
BACK_arg_check          (char a_arg  [LEN_HUND])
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
   if (x_len < 1 || x_len > 2) {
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
   if (x_2nd != '\0' && strchr ("[-+]", x_2nd) == NULL) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(save-back)----------------------*/
   ystrlcpy (MY.my_rback, a_arg, LEN_SHORT);
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                    searching and finding                     ----===*/
/*====================------------------------------------====================*/
static void      o___SEARCH__________________o (void) {;}

short BACK_count  (void)  { return G_nback; }

short
BACK__search            (char a_type, char a_abbr [LEN_SHORT], char a_dir, char a_terse [LEN_TERSE], char r_abbr [LEN_SHORT], char r_terse [LEN_TERSE], char r_name [LEN_LABEL], char r_hex [LEN_TERSE], int *r_value, char d_entry [LEN_HUND])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         i           =    0;
   short       c           =   -1;
   /*---(default)------------------------*/
   if (r_abbr  != NULL)  strcpy (r_abbr, "");
   if (r_terse != NULL)  strcpy (r_terse, "");
   if (r_name  != NULL)  strcpy (r_name , "");
   if (r_hex   != NULL)  strcpy (r_hex  , "");
   if (r_value != NULL)  *r_value = 0;
   if (d_entry != NULL)  strcpy (d_entry, "");
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   DEBUG_CONF   yLOG_char    ("a_type"    , a_type);
   /*---(quick-out)----------------------*/
   DEBUG_CONF    yLOG_value   ("G_nback"   , G_nback);
   --rce;  if (G_nback == 0) {
      if (d_entry != NULL) strcpy (d_entry, "(empty)");
      DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce; if (a_type == 'a' && a_abbr  == NULL) {
      DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce; if (a_type == 't' && a_terse == NULL) {
      DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(by cursor)----------------------*/
   --rce;  if (a_type == '>') {
      DEBUG_CONF    yLOG_char    ("a_dir"     , a_dir);
      c = G_cback;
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
         c = G_nback - 1;  break;
      }
      DEBUG_CONF    yLOG_value   ("c"         , c);
      /*---(check limits)----------------*/
      if (c < 0) {
         DEBUG_CONF    yLOG_note    ("attempted to go before head");
         if (d_entry != NULL) strcpy (d_entry, "(underrun)");
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      if (c >= MAX_BACK) {
         DEBUG_CONF    yLOG_note    ("attempted to go after max");
         if (d_entry != NULL) strcpy (d_entry, "(overrun)");
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      if (c >= G_nback) {
         DEBUG_CONF    yLOG_note    ("attempted to go after tail");
         if (d_entry != NULL) strcpy (d_entry, "(n/a)");
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      /*---(done)------------------------*/
   }
   /*---(by abbreviation)----------------*/
   else if (a_type != 0 && strchr ("at", a_type) != NULL) {
      DEBUG_CONF    yLOG_info    ("a_abbr"    , a_abbr);
      DEBUG_CONF    yLOG_info    ("a_terse"   , a_terse);
      for (i = 0; i < G_nback; ++i) {
         DEBUG_CONF    yLOG_complex ("check"     , "%2d) %-2.2s %s", i, G_backs  [i].bg_abbr, G_backs  [i].bg_terse);
         if (a_type == 'a' && strcmp (G_backs  [i].bg_abbr , a_abbr ) != 0)  continue;
         if (a_type == 't' && strcmp (G_backs  [i].bg_terse, a_terse) != 0)  continue;
         c  = i;
         break;
      }
      DEBUG_CONF    yLOG_value   ("c"         , c);
      --rce;  if (c == -1) {
         DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(trouble)------------------------*/
   else {
      DEBUG_CONF    yLOG_note    ("neither a_dir or a_abbr provided");
      DEBUG_CONF    yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save position)------------------*/
   G_cback = c;
   /*---(save-back)-------------------*/
   if (r_abbr  != NULL)  ystrlcpy (r_abbr , G_backs [c].bg_abbr , LEN_SHORT);
   if (r_terse != NULL)  ystrlcpy (r_terse, G_backs [c].bg_terse, LEN_TERSE);
   if (r_name  != NULL)  ystrlcpy (r_name , G_backs [c].bg_name , LEN_LABEL);
   if (r_hex   != NULL)  ystrlcpy (r_hex  , G_backs [c].bg_hex  , LEN_TERSE);
   if (r_value != NULL)  *r_value = G_backs [c].bg_value;
   if (d_entry != NULL)  ystrlcpy (d_entry, BACK__entry (c)    , LEN_HUND);
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return c;
}

short
BACK_by_abbr            (char a_abbr [LEN_SHORT], char r_terse [LEN_TERSE], char r_name [LEN_LABEL], char r_hex [LEN_TERSE], int *r_value, char d_entry [LEN_HUND])
{
   return BACK__search ('a', a_abbr, -1, NULL, NULL, r_terse, r_name, r_hex, r_value, d_entry);
}

char*
BACK_by_abbr_direct     (char a_abbr [LEN_SHORT])
{
   BACK__search ('a', a_abbr, -1, NULL, NULL, NULL, NULL, NULL, NULL, G_print);
   return G_print;
}

short
BACK_by_terse           (char a_terse [LEN_TERSE], char r_abbr [LEN_SHORT], char r_name [LEN_LABEL], char r_hex [LEN_TERSE], int *r_value, char d_entry [LEN_HUND])
{
   return BACK__search ('t', NULL, -1, a_terse, r_abbr, NULL, r_name, r_hex, r_value, d_entry);
}

short
BACK_by_cursor          (char a_dir, char r_abbr [LEN_SHORT], char r_terse [LEN_TERSE], char r_name [LEN_LABEL], char r_hex [LEN_TERSE], int *r_value, char d_entry [LEN_HUND])
{
   return BACK__search ('>', NULL, a_dir, NULL, r_abbr, r_terse, r_name, r_hex, r_value, d_entry);
}

char*
BACK_by_cursor_direct   (char a_dir)
{
   BACK__search ('>', NULL, a_dir, NULL, NULL, NULL, NULL, NULL, NULL, G_print);
   return G_print;
}



/*====================------------------------------------====================*/
/*===----                          creation                            ----===*/
/*====================------------------------------------====================*/
static void      o___CREATE__________________o (void) {;}

char
BACK_handler            (char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_recd      [LEN_RECD]  = "";
   char        t           [LEN_HUND]  = "";
   char       *p           = NULL;
   char       *q           = "§";
   int         l           =    0;
   int         c           =    0;
   double      v           =  0.0;
   int         n           =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_CONF   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   DEBUG_CONF   yLOG_info    ("a_recd"    , a_recd);
   --rce;  if (strncmp (a_recd, "background ", 11) != 0) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*---(prepare)---------------------*/
   ystrlcpy (x_recd, a_recd, LEN_RECD);
   p = strtok (x_recd, q);
   DEBUG_CONF   yLOG_point   ("p"         , p);
   /*---(parse record)----------------*/
   --rce;  while (p != NULL) {
      ystrlcpy  (t, p, LEN_HUND);
      ystrltrim (t, ySTR_BOTH, LEN_HUND);
      l = strlen (t);
      DEBUG_CONF   yLOG_complex ("parse"     , "%d, %2då%sæ", c, l, t);
      switch (c) {
      case  1 :  /* color abbr           */
         if (l < 1)  { rc = -c; break; }
         n = BACK_by_abbr (t, NULL, NULL, NULL, NULL, NULL);
         if (n >= 0) {
            DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
         ystrlcpy  (G_backs [G_nback].bg_abbr, t, LEN_TERSE);
         DEBUG_CONF   yLOG_info    ("abbr"      , G_backs [G_nback].bg_abbr);
         break;
      case  2 :  /* color terse          */
         if (l < 5)  { rc = -c; break; }
         ystrlcpy  (G_backs [G_nback].bg_terse, t, LEN_TERSE);
         DEBUG_CONF   yLOG_info    ("terse"     , G_backs [G_nback].bg_terse);
         break;
      case  3 :  /* full description     */
         if (l < 3)  { rc = -c; break; }
         ystrlcpy  (G_backs [G_nback].bg_name , t, LEN_LABEL);
         DEBUG_CONF   yLOG_info    ("name"      , G_backs [G_nback].bg_name);
         break;
      case  4 :  /* hex color value      */
         if (l != 7)  { rc = -c; break; }
         ystrlcpy  (G_backs [G_nback].bg_hex  , t, LEN_TERSE);
         DEBUG_CONF   yLOG_info    ("hex"       , G_backs [G_nback].bg_hex);
         rc = yconv_2hex (t, NULL, &v);
         G_backs [G_nback].bg_value = v;
         DEBUG_CONF   yLOG_value   ("value"     , G_backs [G_nback].bg_value);
         break;
      }
      if (rc < 0)  break;
      ++c;
      p = strtok (NULL, q);
      DEBUG_CONF   yLOG_point   ("p"         , p);
   }
   /*---(trouble)---------------------*/
   DEBUG_CONF   yLOG_value   ("c"         , c);
   DEBUG_CONF   yLOG_value   ("rc"        , rc);
   --rce;  if (c < 5 || rc < 0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(advance)---------------------*/
   ++G_nback;
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                       set background                         ----===*/
/*====================------------------------------------====================*/
static void      o___SETTING_________________o (void) {;}

char
BACK_set                (char a_abbr [LEN_SHORT], char a_terse [LEN_TERSE])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        n           =   -1;
   char        x_abbr      [LEN_SHORT] = "";
   char        x_terse     [LEN_TERSE] = "";
   char        x_hex       [LEN_TERSE] = "";
   int         x_value     =    0;
   char        x_cmd       [LEN_HUND]  = "";
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(find background)----------------*/
   if (a_abbr != NULL) {
      n = BACK_by_abbr (a_abbr, x_terse, NULL, x_hex, &x_value, NULL);
      DEBUG_PROG   yLOG_value   ("by_abbr"   , n);
      ystrlcpy (x_abbr, a_abbr, LEN_SHORT);
   } else if (a_terse != NULL) {
      n = BACK_by_terse (a_terse, &x_abbr, NULL, x_hex, &x_value, NULL);
      DEBUG_PROG   yLOG_value   ("by_terse"  , n);
      ystrlcpy (x_terse, a_terse, LEN_TERSE);
   }
   --rce;  if (n < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG   yLOG_info    ("x_abbr"    , x_abbr);
   DEBUG_PROG   yLOG_info    ("x_terse"   , x_terse);
   /*---(set background)-----------------*/
   DEBUG_GRAF  yLOG_info    ("x_hex"     , x_hex);
   DEBUG_GRAF  yLOG_value   ("x_value"   , x_value);
   printf ("\e]6;0;true");
   printf ("\e]6;2;tint;bg;0x%06x", x_value);
   /*---(set environment)----------------*/
   /*> printf  ("export theia_back=\"%s\";\n", x_terse);                              <*/
   /*> sprintf (x_cmd, "export theia_back=\"%s\";", x_terse);                         <* 
    *> DEBUG_GRAF  yLOG_info    ("x_cmd"     , x_value);                              <* 
    *> rc = system (x_cmd);                                                           <*/
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                      reporting/output                        ----===*/
/*====================------------------------------------====================*/
static void      o___OUTPUT__________________o (void) {;}

char*
BACK__entry             (int n)
{
   /*---(locals)-----------+-----+-----+-*/
   char        x_terse     [LEN_TERSE] = "";
   char        x_name      [LEN_TITLE] = "";
   char        x_hex       [LEN_TERSE] = "";
   char        x_value     [LEN_LABEL] = "";
   /*---(defenses)-----------------------*/
   if (n <  -3)        return "(underflow)";
   if (n >= G_nback)   return "(n/a)";
   if (n >= MAX_BACK)  return "(overflow)";
   /*---(helpers)------------------------*/
   if (n <  -1) {
      ystrlcpy (G_print, "ab  terse--  name----------------  hex----  -----value  Ï", LEN_HUND);
      if (n == -2)  G_print [0] = G_print [1] = '#';
      return G_print;
   }
   if (n == -1) {
      ystrlcpy (G_print, "´·  ´······  ´···················  ´······  ·········-  Ï", LEN_HUND);
      return G_print;
   }
   /*---(back line)----------------------*/
   ystrlcpy (x_terse, yconv_pad_direct  (G_backs [n].bg_terse,  8, '‡', '.', '*'), LEN_TERSE);
   ystrlcpy (x_name , yconv_pad_direct  (G_backs [n].bg_name , 20, '‡', '.', '*'), LEN_TITLE);
   ystrlcpy (x_hex  , yconv_pad_direct  (G_backs [n].bg_hex  ,  7, '‡', '.', '*'), LEN_TERSE);
   ystrlcpy (x_value, yconv_padn_direct (G_backs [n].bg_value, 10, '†', '.', '*'), LEN_LABEL);
   sprintf (G_print, "%-2.2s  %-7.7s  %-20.20s  %-7.7s  %-10.10s  Ï",
         G_backs [n].bg_abbr , x_terse, x_name, x_hex, x_value);
   /*---(complete)-----------------------*/
   return G_print;
}

char
BACK_report             (char a_real)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_file      [LEN_HUND]  = "";
   FILE       *f           = NULL;
   int         i           =    0;
   int         c           =    0;
   char        x_curr      [LEN_TERSE] = "";
   char        x_save      [LEN_TERSE] = "";
   char       *x_title     = "inventory of possible eterm background shades";
   char        x_labels    [LEN_HUND]  = "";
   char        x_sizing    [LEN_HUND]  = "";
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(set file)-----------------------*/
   DEBUG_PROG   yLOG_char    ("a_real"    , a_real);
   if (a_real == 'y')  strcpy (x_file, THEIA_OUTPUT);
   else                strcpy (x_file, THEIA_UOUTPUT);
   DEBUG_PROG   yLOG_info    ("x_file"    , x_file);
   /*---(header)-------------------------*/
   ystrlcpy (x_labels, BACK__entry (-3), LEN_HUND);
   ystrlcpy (x_sizing, BACK__entry (-1), LEN_HUND);
   rc = BASE_header (x_file, x_title, x_labels, x_sizing, NULL, &f);
   DEBUG_PROG   yLOG_value   ("header"    , rc);
   --rce;  if (rc < 0 || f == NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(inventory)----------------------*/
   for (i = 0; i < G_nback; ++i) {
      /*---(save current)----------------*/
      sprintf (x_curr, "%5.5s", G_backs [i].bg_terse);
      /*---(check for break)-------------*/
      if (x_save [0] != x_curr [0]) fprintf (f, "\n%s\n", BACK__entry (-2));
      fprintf (f, "%s\n", BACK__entry (i));
      ++c;
      strcpy (x_save, x_curr);
   }
   /*---(footer)-------------------------*/
   rc = BASE_footer  (c, G_nback, &f);
   DEBUG_PROG   yLOG_value   ("footer"    , rc);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}



static void      o___END_OF_CODE_____________o (void) {;}
/*============================[[    en-code    ]]============================*/
