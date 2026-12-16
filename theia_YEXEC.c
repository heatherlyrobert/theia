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
YEXEC__get_list         (int a_rpid, char a_pubname [LEN_TITLE], char a_cmdline [LEN_RECD], char a_state, int a_ppid)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   long        x_winid     =    0;
   char        x_tty       [LEN_LABEL] = "";
   char        x_lvl       =    0;
   int         x_use       =    0;
   char        x_pubname   [LEN_TITLE] = "";
   char        x_cmdline   [LEN_RECD]  = "";
   int         x_bash      =    0;
   char        x_type      =  '-';
   char        x_purpose   [LEN_LABEL] = "";
   char        x_theia_bg  [LEN_TERSE] = "";
   char        x_theia_fg  [LEN_SHORT] = "";
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_CONF   yLOG_point   ("a_pubname" , a_pubname);
   --rce;  if (a_pubname == NULL) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_CONF   yLOG_info    ("a_pubname" , a_pubname);
   /*---(filter)-------------------------*/
   if (strcmp (a_pubname, "Eterm") != 0) {
      DEBUG_CONF   yLOG_note    ("not an eterm");
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(get current use)----------------*/
   rc = yEXEC_find_eterm_use (a_rpid, &x_lvl, &x_use, x_pubname, x_cmdline, &x_bash);
   DEBUG_CONF   yLOG_value   ("use"       , rc);
   --rce;  if (rc < 0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_CONF   yLOG_value   ("x_lvl"     , x_lvl);
   DEBUG_CONF   yLOG_value   ("x_use"     , x_use);
   DEBUG_CONF   yLOG_info    ("x_pubname" , x_pubname);
   DEBUG_CONF   yLOG_info    ("x_cmdline" , x_cmdline);
   DEBUG_CONF   yLOG_value   ("x_bash"    , x_bash);
   /*---(classify)-----------------------*/
   rc = YEXEC__classify (x_pubname, x_cmdline, &x_type, x_purpose);
   DEBUG_CONF   yLOG_value   ("classify"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_CONF   yLOG_char    ("x_type"    , x_type);
   DEBUG_CONF   yLOG_info    ("x_purpose" , x_purpose);
   /*---(get supporting data)------------*/
   rc = yEXEC_proc_data (x_use, NULL, NULL, &x_winid, x_tty, x_theia_bg, x_theia_fg, NULL, NULL);
   DEBUG_CONF   yLOG_value   ("data"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_CONF   yLOG_value   ("x_winid"   , x_winid);
   DEBUG_CONF   yLOG_info    ("x_tty"     , x_tty);
   /*---(save data to run)---------------*/
   rc = RUN_add_yexec (a_rpid, x_winid, x_tty, x_bash, x_lvl, x_use, x_pubname, x_cmdline, x_type, x_purpose);
   DEBUG_CONF   yLOG_value   ("save"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save color data)----------------*/
   rc = RUN_add_colors ('-', a_rpid, x_theia_bg, x_theia_fg);
   DEBUG_CONF   yLOG_value   ("colors"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return 1;
}


char
YEXEC_get_list         (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(call inventory)-----------------*/
   rc = yEXEC_data_filter (0, "Eterm", 0, YEXEC__get_list);
   DEBUG_CONF   yLOG_value   ("filter"    , rc);
   --rce;  if (rc <  0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
YEXEC__classify         (char a_pubname [LEN_LABEL], char a_cmdline [LEN_RECD], char *r_type, char r_purpose [LEN_LABEL])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        x_type      =  '·';
   char       *p           = NULL;
   char        x_purpose   [LEN_HUND]  = "";
   int         l           =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_type    != NULL)  *r_type = '-';
   if (r_purpose != NULL)  strcpy (r_purpose, "");
   /*---(defense)------------------------*/
   DEBUG_CONF   yLOG_point   ("a_pubname" , a_pubname);
   --rce;  if (a_pubname == NULL) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_CONF   yLOG_info    ("a_pubname" , a_pubname);
   DEBUG_CONF   yLOG_point   ("a_cmdline" , a_cmdline);
   --rce;  if (a_cmdline == NULL) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_CONF   yLOG_info    ("a_cmdline" , a_cmdline);
   /*---(prepare)------------------------*/
   l = strlen (a_cmdline);
   DEBUG_CONF   yLOG_value   ("l"         , l);
   /*---(vi reladed)---------------------*/
   if (strcmp (a_pubname, "vi") == 0) {
      DEBUG_CONF   yLOG_note    ("vi-related");
      /*---(programming editors)---------*/
      if (strncmp (a_cmdline, "vi -c call HBUF_on() -c call HTAG_on() " , 39) == 0) {
         DEBUG_CONF   yLOG_note    ("programming editors");
         if (strncmp (a_cmdline + 39, "unit_head.unit ", 15) != 0) {
            ystrlcpy (x_purpose, a_cmdline + 39, LEN_HUND);
            x_type = 'E';
         } else {
            ystrlcpy (x_purpose, a_cmdline + 54, LEN_HUND);
            x_type = 'U';
         }
         p = strchr (x_purpose, '.');
         if (p != NULL)  p [0] = '\0';
         p = strchr (x_purpose, '_');
         if (p != NULL)  p [0] = '\0';
      }
      /*---(log reviews)-----------------*/
      else if (strcmp (a_cmdline + l - 5, ".ulog") == 0) {
         DEBUG_CONF   yLOG_note    ("ulog reviews");
         ystrlcpy (x_purpose, a_cmdline + 30, LEN_HUND);
         p = strchr (x_purpose, '.');
         if (p != NULL)  p [0] = '\0';
         p = strchr (x_purpose, '_');
         if (p != NULL)  p [0] = '\0';
         x_type = 'L';
      }
      /*---(normal vi sessions)----------*/
      else if (strncmp (a_cmdline, "vi ", 3) == 0) {
         DEBUG_CONF   yLOG_note    ("normal vi use");
         ystrlcpy (x_purpose, a_cmdline + 3, LEN_HUND);
         p = strchr (x_purpose, ' ');
         if (p != NULL)  p [0] = '\0';
         x_type = 'V';
      }
      /*---(other uses of vi)------------*/
      else {
         DEBUG_CONF   yLOG_note    ("alternate vi use");
         x_type = 'v';
      }
      /*---(done)------------------------*/
   }
   /*---(less related)-------------------*/
   else if (strcmp (a_pubname, "less") == 0) {
      if (strcmp (a_cmdline + l - 5, ".urun") == 0) {
         DEBUG_CONF   yLOG_note    ("unit-test results");
         p = strrchr (a_cmdline, ' ');
         ystrlcpy (x_purpose, p + 1, LEN_HUND);
         p = strchr (x_purpose, '.');
         if (p != NULL)  p [0] = '\0';
         p = strchr (x_purpose, '_');
         if (p != NULL)  p [0] = '\0';
         x_type = 'R';
      } else if (strcmp (a_cmdline, "/usr/bin/less") == 0) {
         DEBUG_CONF   yLOG_note    ("man pages");
         ystrlcpy (x_purpose, "man"      , LEN_HUND);
         x_type = 'm';
      } else {
         DEBUG_CONF   yLOG_note    ("alternate less uses");
         ystrlcpy (x_purpose, "·········", LEN_HUND);
         x_type = 'l';
      }
   }
   /*---(theia)--------------------------*/
   else if (strcmp (a_pubname, "theia") == 0) {
      DEBUG_CONF   yLOG_note    ("theia sessions");
      ystrlcpy (x_purpose, "´·´·´·´·´", LEN_HUND);
      x_type = 'Ï';
   }
   /*---(other)--------------------------*/
   else {
      DEBUG_CONF   yLOG_note    ("unclassified uses");
      ystrlcpy (x_purpose, a_pubname, LEN_HUND);
      x_type = '-';
   }
   /*---(save-back)----------------*/
   if (x_type == 'U')  ystrlcat (x_purpose, "_unit", LEN_LABEL);
   if (x_type == 'R')  ystrlcat (x_purpose, "_urun", LEN_LABEL);
   if (x_type == 'L')  ystrlcat (x_purpose, "_ulog", LEN_LABEL);
   /*---(save-back)----------------*/
   if (r_type    != NULL)  *r_type = x_type;
   if (r_purpose != NULL)  ystrlcpy (r_purpose, x_purpose, LEN_LABEL);
   /*---(return)-------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return x_type;
}

char
YEXEC__inventory        (int a_rpid, char a_pubname [LEN_TITLE], char a_cmdline [LEN_RECD], char a_state, int a_ppid)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   long        x_winid     =    0;
   char        x_tty       [LEN_LABEL] = "";
   char        x_lvl       =    0;
   int         x_use       =    0;
   char        x_pubname   [LEN_TITLE] = "";
   char        x_cmdline   [LEN_RECD]  = "";
   int         x_bash      =    0;
   char        x_type      =  '-';
   char        x_purpose   [LEN_LABEL] = "";
   char        x_theia_bg  [LEN_TERSE] = "";
   char        x_theia_fg  [LEN_SHORT] = "";
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_CONF   yLOG_point   ("a_pubname" , a_pubname);
   --rce;  if (a_pubname == NULL) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_CONF   yLOG_info    ("a_pubname" , a_pubname);
   /*---(filter)-------------------------*/
   if (strcmp (a_pubname, "Eterm") != 0) {
      DEBUG_CONF   yLOG_note    ("not an eterm");
      DEBUG_CONF   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(get current use)----------------*/
   rc = yEXEC_find_eterm_use (a_rpid, &x_lvl, &x_use, x_pubname, x_cmdline, &x_bash);
   DEBUG_CONF   yLOG_value   ("use"       , rc);
   --rce;  if (rc < 0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_CONF   yLOG_value   ("x_lvl"     , x_lvl);
   DEBUG_CONF   yLOG_value   ("x_use"     , x_use);
   DEBUG_CONF   yLOG_info    ("x_pubname" , x_pubname);
   DEBUG_CONF   yLOG_info    ("x_cmdline" , x_cmdline);
   DEBUG_CONF   yLOG_value   ("x_bash"    , x_bash);
   /*---(classify)-----------------------*/
   rc = YEXEC__classify (x_pubname, x_cmdline, &x_type, x_purpose);
   DEBUG_CONF   yLOG_value   ("classify"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_CONF   yLOG_char    ("x_type"    , x_type);
   DEBUG_CONF   yLOG_info    ("x_purpose" , x_purpose);
   /*---(get supporting data)------------*/
   rc = yEXEC_proc_data (x_use, NULL, NULL, &x_winid, x_tty, x_theia_bg, x_theia_fg, NULL, NULL);
   DEBUG_CONF   yLOG_value   ("data"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_CONF   yLOG_value   ("x_winid"   , x_winid);
   DEBUG_CONF   yLOG_info    ("x_tty"     , x_tty);
   /*---(save data to run)---------------*/
   rc = RUN_add_yexec (a_rpid, x_winid, x_tty, x_bash, x_lvl, x_use, x_pubname, x_cmdline, x_type, x_purpose);
   DEBUG_CONF   yLOG_value   ("save"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save color data)----------------*/
   rc = RUN_add_colors ('-', a_rpid, x_theia_bg, x_theia_fg);
   DEBUG_CONF   yLOG_value   ("colors"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return 1;
}



char
YEXEC_detail_out        (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_CONF   yLOG_enter   (__FUNCTION__);
   /*---(call inventory)-----------------*/
   rc = yEXEC_data_filter (0, "Eterm", 0, YEXEC__inventory);
   DEBUG_CONF   yLOG_value   ("filter"    , rc);
   --rce;  if (rc <  0) {
      DEBUG_CONF   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_CONF   yLOG_exit    (__FUNCTION__);
   return 0;
}


