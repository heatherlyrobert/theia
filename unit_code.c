/*============================[[    beg-code    ]]============================*/
/*········´ ´·············headers·´ ´·········································*/
#include    "theia.h"
/*········´ ´·····················´ ´·········································*/




static char  s_print  [LEN_HUND] = "";

char*
PROG__unit_title        (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        n           =    0;
   char        x_name      [LEN_HUND]  = "";
   char        x_desk      =    0;
   int         x_eterm     =   -1;
   /*---(begin)--------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(check terminal type)------------*/
   rc = RUN_read   (FILE_RUNTIME);
   sleep (1);
   printf ("\e]2;testing");
   sleep (1);
   printf ("\e[9n");
   sleep (1);
   rc = RUN_gather ();
   DEBUG_PROG   yLOG_value    ("run"       , rc);
   rc = yEXEC_find_my_eterm (getpid (), &(x_eterm));
   DEBUG_PROG   yLOG_value    ("my_eterm"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return "can't find eterm";
   }
   DEBUG_PROG   yLOG_value    ("eterm"     , x_eterm);
   rc = RUN_by_eterm (x_eterm);
   DEBUG_PROG   yLOG_value    ("by_eterm"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return "can't get eterm record";
   }
   n = rc;
   /*> if (r_eterm != NULL)  *r_eterm = x_eterm;                                      <*/
   /*> if (r_title != NULL)  ystrlcpy (r_title, g_runs [n].r_title, LEN_HUND);        <*/
   ystrlcpy (s_print, g_runs [n].r_title, LEN_HUND);
   rc = RUN_write  (FILE_RUNTIME);
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return s_print;
}

char
PROG__unit_quiet   (void)
{
   char        rc          =    0;
   int         x_argc      =    1;
   char       *x_argv [1]  = { "theia" };
   rc = PROG_urgents   (x_argc, x_argv);
   rc = PROG_startup   (x_argc, x_argv);
   return rc;
}

char
PROG__unit_loud    (void)
{
   char        rc          =    0;
   int         x_argc      =    5;
   char       *x_argv [5]  = { "theia_debug", "@@kitchen" , "@@ydesk"  , "@@yexec", "@@yx11"  };
   rc = PROG_urgents   (x_argc, x_argv);
   rc = PROG_startup   (x_argc, x_argv);
   return rc;
}

char       /*----: set up program urgents/debugging --------------------------*/
PROG__unit_end     (void)
{
   /*> PROG_shutdown  ();                                                             <+/   <*/
   return 0;
}

char
BACK__unit_force        (char a_abbr [LEN_TERSE], char a_terse [LEN_TERSE], char a_name [LEN_LABEL], char a_hex [LEN_TERSE])
{
   double      v           =  0.0;
   ystrlcpy  (G_backs [G_nback].b_abbr , a_abbr , LEN_TERSE);
   ystrlcpy  (G_backs [G_nback].b_terse, a_terse, LEN_TERSE);
   ystrlcpy  (G_backs [G_nback].b_name , a_name , LEN_LABEL);
   ystrlcpy  (G_backs [G_nback].b_hex  , a_hex  , LEN_TERSE);
   yconv_2hex  (a_hex, NULL, &v);
   G_backs [G_nback].b_value = v;
   ++G_nback;
   return 0;
}


