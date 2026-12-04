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


tFORE  G_fores     [MAX_FORE];
int    G_nfore     = 0;;
int    G_cfore     = 0;;



/*====================------------------------------------====================*/
/*===----                         program level                        ----===*/
/*====================------------------------------------====================*/
static void      o___PROGRAM_________________o (void) {;}

char
FORE__purge             (void)
{
   /*---(locals)-----------+-----+-----+-*/
   int         i           =    0;
   int         j           =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_senter  (__FUNCTION__);
   /*---(clear table)--------------------*/
   for (i = 0; i < MAX_FORE; ++i)  {
      ystrlcpy (G_fores [i].f_abbr, "·", LEN_TERSE);
      ystrlcpy (G_fores [i].f_name, "·", LEN_LABEL);
      G_fores [i].f_style     = '·';
      for (j = 0; j < MAX_ENTRIES; ++j)  {
         ystrlcpy (G_fores [i].f_hex [j], "·", LEN_TERSE);
         G_fores [i].f_value [j]  =   0;
      }
   }
   /*---(clear globals)------------------*/
   G_cfore = 0;
   G_nfore = 0;
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_sexit   (__FUNCTION__);
   return 0;
}

char FORE_init   (void)  {  return FORE__purge ();  }
char FORE_wrap   (void)  {  return FORE__purge ();  }



/*====================------------------------------------====================*/
/*===----                    searching and finding                     ----===*/
/*====================------------------------------------====================*/
static void      o___SEARCH__________________o (void) {;}

short FORE_count  (void)  { return G_nfore; }

char
FORE_by_abbr       (char a_abbr [LEN_TERSE], char r_name [LEN_LABEL], char *r_style, char d_entry [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         i           =    0;
   /*---(default)------------------------*/
   if (r_name  != NULL)  strcpy (r_name , "");
   if (r_style != NULL)  *r_style = '·';
   if (d_entry != NULL)  strcpy (d_entry, "");
   /*---(find fore)----------------------*/
   --rce;  if (a_abbr  == NULL)  return rce;
   G_cfore   = 0;
   for (i = 0; i < G_nfore; ++i) {
      if (strcmp (G_fores  [i].f_abbr, a_abbr) != 0)  continue;
      G_cfore  = i;
      return i;
   }
   /*---(complete)-----------------------*/
   return --rce;
}

char
FORE_create             (cchar a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_recd      [LEN_RECD]  = "";
   char        t           [LEN_LABEL] = "";
   char       *p           = NULL;
   char       *q           = "§";
   int         l           =    0;
   int         c           =    0;
   double      v           =  0.0;
   int         n           =    0;
   int         x_hex       =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_CONF   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   DEBUG_CONF   yLOG_info    ("a_recd"    , a_recd);
   --rce;  if (strncmp (a_recd, "foreground ", 11) != 0) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*---(prepare)---------------------*/
   ystrlcpy (x_recd, a_recd, LEN_RECD);
   p = strtok (x_recd, q);
   DEBUG_CONF   yLOG_point   ("p"         , p);
   /*---(parse record)----------------*/
   --rce;  while (p != NULL) {
      ystrlcpy  (t, p, LEN_LABEL);
      ystrltrim (t, ySTR_BOTH, LEN_LABEL);
      l = strlen (t);
      DEBUG_CONF   yLOG_complex ("parse"     , "%d, %2då%sæ", c, l, t);
      switch (c) {
      case  1 :  /* font color abbrev    */
         if (l != 3)  { rc = -c; break; }
         rc = yconv_2hex (t, NULL, &v);
         if (rc <  0)  { rc = -c; break; }
         n = FORE_by_abbr (t + 1, NULL, NULL, NULL);
         if (n >= 0) {
            DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
         ystrlcpy  (G_fores [G_nfore].f_abbr, t + 1, LEN_TERSE);
         DEBUG_CONF   yLOG_info    ("f_abbr"    , G_fores [G_nfore].f_abbr);
         break;
      case  2 :  /* full name            */
         if (l < 3)  { rc = -c; break; }
         ystrlcpy  (G_fores [G_nfore].f_name , t, LEN_LABEL);
         DEBUG_CONF   yLOG_info    ("name"      , G_fores [G_nfore].f_name);
         break;
      case  3 :  /* style                */
         if (l != 1)  { rc = -c; break; }
         G_fores [G_nfore].f_style = t [0];
         DEBUG_CONF   yLOG_char    ("style"     , G_fores [G_nfore].f_style);
         break;
      default  : /* hex values           */
         if (l != 7)  { rc = -c; break; }
         ystrlcpy  (G_fores [G_nfore].f_hex [c - 4] , t, LEN_TERSE);
         DEBUG_CONF   yLOG_info    ("hex"       , G_fores [G_nfore].f_hex [c - 4]);
         rc = yconv_2hex (t, NULL, &v);
         if (rc <  0)  { rc = -c; break; }
         G_fores [G_nfore].f_value [c - 4] = v;
         DEBUG_CONF   yLOG_value   ("value"     , G_fores [G_nfore].f_value [c - 4]);
         break;
      }
      if (rc < 0)  break;
      ++c;
      if (c >= 20) break;
      p = strtok (NULL, q);
      DEBUG_CONF   yLOG_point   ("p"         , p);
   }
   /*---(trouble)---------------------*/
   DEBUG_CONF   yLOG_value   ("c"         , c);
   DEBUG_CONF   yLOG_value   ("rc"        , rc);
   --rce;  if (c < 20 || rc < 0) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*---(advance)---------------------*/
   ++G_nfore;
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
FORE_set           (char a_abbr [LEN_SHORT])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        n           =    0;
   char        i           =    0;
   char        x           =    0;
   char        x_bold      =    0;
   char        x_slot      =    0;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_PROG   yLOG_info    ("a_abbr"     , a_abbr);
   --rce;  if (a_abbr == NULL) {
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*---(find background)----------------*/
   n = FORE_by_abbr (a_abbr, NULL, NULL, NULL);
   DEBUG_PROG   yLOG_value   ("by_abbr"   , n);
   --rce;  if (n < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG   yLOG_info    ("name"      , G_fores [n].f_name);
   /*---(set actual)---------------------*/
   ystrlcpy (my.fore_act, a_abbr, LEN_TERSE);
   /*---(set background)-----------------*/
   for (i = 0; i < 16; ++i) {
      x = ((int) i / 2) - 0 + ((i % 2) *  8);
      printf ("\e]P%1x%06x", x, G_fores [n].f_value [i]);
      /*> printf ("%2d color %d to å%06xæ\n", i, x, G_fores [n].f_value [i]);           <*/
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                      reporting/output                        ----===*/
/*====================------------------------------------====================*/
static void      o___OUTPUT__________________o (void) {;}

char
FORE_report        (FILE *f)
{
   /*---(locals)-----------+-----+-----+-*/
   int         i           =    0;
   int         c           =    0;
   char        x_curr      [LEN_TERSE] = "";
   char        x_save      [LEN_TERSE] = "";
   /*---(header)-------------------------*/
   fprintf (f, "## %s\n", P_ONELINE);
   fprintf (f, "##   inventory of possible eterm foreground/font color schemes\n");
   fprintf (f, "##\n");
   fprintf (f, "## usage : theia <f>\n");
   fprintf (f, "##    where <f> is the double letter listed in the first column\n");
   fprintf (f, "##\n");
   fprintf (f, "##    $ theia f¦      ## sets background as f =forest green\n");
   fprintf (f, "##    $ theia c-¦     ## sets background as f =darker crimson\n");
   fprintf (f, "##\n");
   fprintf (f, "## the normal base back colors are nearly always enough, but\n");
   fprintf (f, "## having used this for many years, i created the variants\n");
   fprintf (f, "## for contrast and to adjust for lighter and darker desktops\n");
   /*---(inventory)----------------------*/
   fprintf (f, "\n##===[[ BASE BACK COLORS]]==========================#\n");
   fprintf (f, "\n##  terse-   ---name-------------  --hex--  ---val---\n");
   c = 0;
   for (i = 0; i < G_nback; ++i) {
      if (G_backs [i].b_terse [5] != '·')   continue;
      if (c %  5 == 0)                    fprintf (f, "\n");
      fprintf (f, "%-2.2s  %-6.6s   %-20.20s  %-7.7s  %9d\n",
            G_backs [i].b_abbr , G_backs [i].b_terse,
            G_backs [i].b_name , G_backs [i].b_hex  , G_backs [i].b_value);
      ++c;
   }
   fprintf (f, "\n## %d bases\n\n", c);
   /*---(inventory)----------------------*/
   fprintf (f, "\n##===[[ BACK VARIATIONS ]]==========================#\n");
   c = 0;
   for (i = 0; i < G_nback; ++i) {
      sprintf (x_curr, "%5.5s", G_backs [i].b_terse);
      if (c % 25 == 0)                    fprintf (f, "\n##  terse-   ---name-------------  --hex--  ---val---\n");
      if (strcmp (x_curr, x_save) != 0)   fprintf (f, "\n");
      fprintf (f, "%-2.2s  %-6.6s   %-20.20s  %-7.7s  %9d\n",
            G_backs [i].b_abbr , G_backs [i].b_terse,
            G_backs [i].b_name , G_backs [i].b_hex  , G_backs [i].b_value);
      ++c;
      ystrlcpy (x_save, x_curr, LEN_TERSE);
   }
   fprintf (f, "\n## %d bases plus variants\n\n", c);
   /*---(footer)-------------------------*/
   fprintf (f, "## end-of-data.  done, finito, completare, whimper [Ï´···\n");
   /*---(complete)-----------------------*/
   return 0;
}



/*====================------------------------------------====================*/
/*===----                      unit test accessor                      ----===*/
/*====================------------------------------------====================*/
static void      o___UNITTEST________________o (void) {;}

/*> char                                                                                                                           <* 
 *> FORE__unit_force        (char a_abbr [LEN_TERSE], char a_terse [LEN_TERSE], char a_name [LEN_LABEL], char a_hex [LEN_TERSE])   <* 
 *> {                                                                                                                              <* 
 *>    double      v           =  0.0;                                                                                             <* 
 *>    ystrlcpy  (G_fores [G_nfore].b_abbr , a_abbr , LEN_TERSE);                                                                  <* 
 *>    ystrlcpy  (G_fores [G_nfore].b_terse, a_terse, LEN_TERSE);                                                                  <* 
 *>    ystrlcpy  (G_fores [G_nfore].b_name , a_name , LEN_LABEL);                                                                  <* 
 *>    ystrlcpy  (G_fores [G_nfore].b_hex  , a_hex  , LEN_TERSE);                                                                  <* 
 *>    yconv_2hex (a_hex, NULL, &v);                                                                                                      <* 
 *>    G_fores [G_nfore].b_value = v;                                                                                              <* 
 *>    ++G_nfore;                                                                                                                  <* 
 *>    return 0;                                                                                                                   <* 
 *> }                                                                                                                              <*/

char*            /*--> unit test accessor ------------------------------*/
FORE__unit              (char *a_question, int n)
{
   /*---(locals)-----------+-----------+-*/
   int         c           =    0;
   /*---(prepare)------------------------*/
   ystrlcpy  (unit_answer, "FORE             : question not understood", LEN_HUND);
   /*---(crontab name)-------------------*/
   if      (strcmp (a_question, "count"   )        == 0) {
      snprintf (unit_answer, LEN_HUND, "FORE count       : %d", G_nfore);
   }
   else if (strcmp (a_question, "entry"   )        == 0) {
      snprintf (unit_answer, LEN_HUND, "FORE entry  (%2d) : %-2.2s  %-15.15s  %-7.7s/%-9d  %-7.7s/%-9d  %-7.7s/%d", n, G_fores [n].f_abbr, G_fores [n].f_name, G_fores [n].f_hex [0], G_fores [n].f_value [0], G_fores [n].f_hex [7], G_fores [n].f_value [7], G_fores [n].f_hex [15], G_fores [n].f_value [15]);
   }
   /*---(complete)-----------------------*/
   return unit_answer;
}
