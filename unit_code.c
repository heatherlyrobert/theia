/*============================[[    beg-code    ]]============================*/
/*········´ ´·············headers·´ ´·········································*/
#include    "theia.h"
#include    <yEXEC_solo.h>
#include    <yEXEC_uver.h>
/*········´ ´·····················´ ´·········································*/



/*====================------------------------------------====================*/
/*===----                  unit-test end-points                        ----===*/
/*====================------------------------------------====================*/
static void  o___ENDPOINTS_______o () { return; }

char
PROG__unit_quiet   (void)
{
   char        rc          =    0;
   int         x_argc      =    1;
   char       *x_argv [1]  = { "theia" };
   rc = PROG_debugging (x_argc, x_argv);
   rc = PROG_startup   (x_argc, x_argv);
   return rc;
}

char
PROG__unit_loud    (void)
{
   char        rc          =    0;
   int         x_argc      =    5;
   char       *x_argv [5]  = { "theia_debug", "@@kitchen" , "@@ydesk"  , "@@yexec", "@@yx11"  };
   rc = PROG_debugging (x_argc, x_argv);
   rc = PROG_startup   (x_argc, x_argv);
   return rc;
}

char       /*----: set up program urgents/debugging --------------------------*/
PROG__unit_end     (void)
{
   /*> PROG_shutdown  ();                                                             <+/   <*/
   return 0;
}



/*====================------------------------------------====================*/
/*===----                      unit-testing                            ----===*/
/*====================------------------------------------====================*/
static void  o___STRING__________o () { return; }

char
PROG_pseudo_string      (char a_type, char a_string [LEN_FULL])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =   -5;
   char        rc          =    0;
   char        x_argc      =    0;
   char       *x_argv      [LEN_TERSE];
   char        x_disp      [LEN_FULL]  = "";
   /*---(header)-------------------------*/
   DEBUG_PROG  yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_PROG    yLOG_point   ("a_string"     , a_string);
   --rce;  if (a_string == NULL) {
      DEBUG_PROG  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG    yLOG_info    ("a_string"     , a_string);
   /*---(parse)--------------------------*/
   rc = yexec_uparse (a_string, &x_argc, x_argv, x_disp);
   DEBUG_PROG  yLOG_value   ("config"    , rc);
   --rce;  if (rc <  0) {
      DEBUG_PROG  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG    yLOG_info    ("x_disp"       , x_disp);
   /*---(execute)------------------------*/
   DEBUG_PROG  yLOG_char    ("a_type"    , a_type);
   --rce;  switch (a_type) {
   case 'd' :
      /*---(args-only)-------------------*/
      rc = PROG_debugging  (x_argc, x_argv);
      DEBUG_PROG  yLOG_value     ("debugging" , rc);
      break;
   case 'i' :
      /*---(args-only)-------------------*/
      rc = PROG__init      (x_argc, x_argv);
      DEBUG_PROG  yLOG_value     ("init"      , rc);
      break;
   case 'a' :
      /*---(args-only)-------------------*/
      rc = PROG__args      (x_argc, x_argv);
      DEBUG_PROG  yLOG_value     ("args"      , rc);
      break;
   case 's' :
      /*---(startup-only)----------------*/
      rc = PROG_startup    (x_argc, x_argv);
      DEBUG_ARGS  yLOG_value     ("startup"   , rc);
      break;
   case 'm' :
      /*---(main/pseudo)-----------------*/
      rc = PROG_pseudo     (x_argc, x_argv);
      DEBUG_PROG  yLOG_value     ("main"      , rc);
      break;
   default  :
      /*---(unknown)---------------------*/
      DEBUG_PROG  yLOG_note    ("a_type is unknown/illegal");
      DEBUG_PROG  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check trouble)------------------*/
   if (rc <  0) {
      DEBUG_PROG  yLOG_exitr   (__FUNCTION__, rc);
      return rc;
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG  yLOG_exit  (__FUNCTION__);
   return rc;
}



/*====================------------------------------------====================*/
/*===----                  unit-test helpers                           ----===*/
/*====================------------------------------------====================*/
static void  o___HELPER__________o () { return; }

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
   rc = EXIM_read   ('y');
   sleep (1);
   printf ("\e]2;testing");
   sleep (1);
   printf ("\e[9n");
   sleep (1);
   /*> rc = RUN_gather ();                                                            <*/
   DEBUG_PROG   yLOG_value    ("run"       , rc);
   rc = yEXEC_find_my_eterm (getpid (), &(x_eterm));
   DEBUG_PROG   yLOG_value    ("my_eterm"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return "can't find eterm";
   }
   DEBUG_PROG   yLOG_value    ("eterm"     , x_eterm);
   rc = RUN_by_eterm (x_eterm, NULL, NULL, NULL, NULL);
   DEBUG_PROG   yLOG_value    ("by_eterm"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return "can't get eterm record";
   }
   n = rc;
   /*> if (r_eterm != NULL)  *r_eterm = x_eterm;                                      <*/
   /*> if (r_title != NULL)  ystrlcpy (r_title, G_runs [n].ru_title, LEN_HUND);        <*/
   ystrlcpy (G_print, G_runs [n].ru_title, LEN_HUND);
   rc = EXIM_write  ('y');
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return G_print;
}

char
BACK__unit_force        (char a_abbr [LEN_TERSE], char a_terse [LEN_TERSE], char a_name [LEN_LABEL], char a_hex [LEN_TERSE])
{
   double      v           =  0.0;
   ystrlcpy  (G_backs [G_nback].bg_abbr , a_abbr , LEN_TERSE);
   ystrlcpy  (G_backs [G_nback].bg_terse, a_terse, LEN_TERSE);
   ystrlcpy  (G_backs [G_nback].bg_name , a_name , LEN_LABEL);
   ystrlcpy  (G_backs [G_nback].bg_hex  , a_hex  , LEN_TERSE);
   yconv_2hex  (a_hex, NULL, &v);
   G_backs [G_nback].bg_value = v;
   ++G_nback;
   return 0;
}

char
RUN__unit_force         (int a_eterm, char a_hex [LEN_TERSE], char a_back [LEN_TERSE], char a_fore [LEN_SHORT], char a_purpose [LEN_LABEL])
{
   /*---(locals)-----------+-----------+-*/
   char        rc          =    0;
   char        x_hex       [LEN_TERSE] = "";
   double      v           =  0.0;
   int         c           =    0;
   /*> G_runs [G_nrun].ru_eterm = a_eterm;                                            <*/
   /*> ystrlcpy  (G_runs [c].ru_back , a_back , LEN_TERSE);                           <*/
   /*> ystrlcpy  (G_runs [c].ru_fore , a_fore , LEN_TERSE);                           <*/
   ystrlcpy  (x_hex  , a_hex  , LEN_TERSE);
   ystrldchg (x_hex, '0', '·' , LEN_TERSE);
   yconv_2hex (a_hex, NULL, &v);
   /*> G_runs [c].ru_winid = v;                                                       <*/
   /*> ystrlcpy  (G_runs [c].ru_purpose, a_purpose, LEN_LABEL);                       <*/
   rc = RUN_add_eterm  (a_eterm);
   rc = RUN_add_yexec  (a_eterm, (long) v, "", 0, 0, 0, "", "", '´', a_purpose);
   rc = RUN_add_colors ('y', a_eterm, a_back, a_fore);
   /*> G_runs [c].ru_verified = '°';                                                  <*/
   return 0;
}

static void      o___END_OF_CODE_____________o (void) {;}
