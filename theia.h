/*===[[ HEADER GUARD ]]=======================================================*/
/*········´ ´···············guard·´ ´·········································*/
#ifndef     THEIA_guard
#define     THEIA_guard             loaded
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




/*===============================[[ beg code ]]===============================*/
/*===[[ ONE_LINERS ]]=========================================================*/
/*                      ´·········1·········2·········3·········4·········5·········6·········7*/
/*--------- 12345678901 ´123456789-123456789-123456789-123456789-123456789-123456789-123456789-*/
/*········· ··········· ´·····························´········································*/
#define     P_FOCUS     "WM (window_manager)"
#define     P_NICHE     "tc (terminal_configuration)"
#define     P_SUBJECT   "eterm configuration and tracking"
#define     P_PURPOSE   "aesthetic configuration and tracking for terminal windows"
/*········· ··········· ´·····························´········································*/
#define     P_NAMESAKE  "theia-euryphaessa (wide-shinning)"
#define     P_PRONOUCE  "thee·uh yur·ee·fray·shee·uh"
#define     P_HERITAGE  "goddess of sight and the light of the clear blue sky"
#define     P_BRIEFLY   "light of the clear blue sky"
#define     P_IMAGERY   "glittering woman, mother of helios (sun), selene (moon), and eos (dawn)"
#define     P_REASON    "the goddess of light and sky makes my environment beautiful"
/*········· ··········· ´·····························´········································*/
#define     P_ONELINE   P_NAMESAKE " " P_SUBJECT
#define     P_FORMAL    P_NAMESAKE " " P_BRIEFLY
/*········· ··········· ´·····························´········································*/
#define     P_BASENAME  "theia"
#define     P_HOMEDIR   "/home/system/theia.xwin_terminal_configurator"
#define     P_FULLPATH  "/usr/local/bin/theia"
#define     P_SUFFIX    "ttys"
#define     P_CONTENT   "inventory of current eterm data"
/*········· ··········· ´·····························´········································*/
#define     P_SYSTEM    "gnu/linux   (powerful, ubiquitous, technical, and hackable)"
#define     P_LANGUAGE  "ansi-c      (wicked, limitless, universal, and everlasting)"
#define     P_COMPILER  "gcc 5.3.0"
#define     P_CODESIZE  "large       (appoximately 10,000 slocl)"
/*········· ··········· ´·····························´········································*/
#define     P_DEPSTDC   "stdio,stdlib,string,math,fnctl"
#define     P_DEPPOSIX  ""
#define     P_DEPSECURE ""
#define     P_DEPEXTEND ""
#define     P_DEPCORE   "yLOG,yURG,ySTR"
#define     P_DEPVIKEY  ""
#define     P_DEPGRAPH  "ncurses"
#define     P_DEPOTHER  "yEXEC,yX11"
#define     P_DEPSOLO   "yDLST_solo"
#define     P_DEPALIEN  ""
/*········· ··········· ´·····························´········································*/
#define     P_AUTHOR    "heatherlyrobert"
#define     P_CREATED   "2014-01"
/*········· ··········· ´·····························´········································*/
#define     P_VERMAJOR  "1.--, running every day in production"
#define     P_VERMINOR  "1.1-, update standard"
#define     P_VERNUM    "1.1h"
#define     P_VERTXT    "writing new runtime file unit-tested"
/*········· ··········· ´·····························´········································*/
#define     P_PRIORITY  "direct, simple, brief, vigorous, and lucid (h.w. fowler)"
#define     P_PRINCIPAL "[grow a set] and build your wings on the way down (r. bradbury)"
#define     P_REMINDER  "there are many better options, but i *own* every byte of this one"
/*········· ··········· ´·····························´········································*/
/*--------- 12345678901 ´123456789-123456789-123456789-123456789-123456789-123456789-123456789-*/



/*===[[ HEADER ]]============================================================*/

/*   focus         : (WM) window_manager
 *   niche         : (tc) terminal_configuration
 *   heritage      : theia (titaness of sight and light of clear blue sky)
 *   purpose       : interactive configuration for terminal windows
 *
 *   base_system   : gnu/linux   (powerful, ubiquitous, technical, and hackable)
 *   lang_name     : ansi-c      (wicked, limitless, universal, and everlasting)
 *   dependencies  : ncurses, yLOG
 *   size          : small       (less than 2,000 slocL)
 * 
 *   author        : rob_heatherly
 *   created       : 2014-01
 *   priorities    : direct, simple, brief, vigorous, and lucid (h.w. fowler)
 *   end goal      : loosely coupled, strict interface, maintainable, portable
 *
 */
/*===[[ SUMMARY ]]===========================================================*/

/*   theia euryphaessa (wide-shinning) is one of the twelve greek titans and
 *   titaness of sight and the light of the clear blue sky.  she is the consort
 *   of hyperion and mother to helios (sun), selene (moon), and eos (dawn).
 *   she is the goddess who endowed gold, silver, and gems with their
 *   brilliance and intrinsic value.
 *
 *
 *
 */


/*===[[ PURPOSE ]]===========================================================*/

/*   theia is a configurator for eterm windows (my primary environment).  its
 *   goal is to provide an interactive method to beaufifully match eterm
 *   background and font colors with the desktop environment including other
 *   eterm windows.
 *
 *   while eterms are capable of being gorgeous and contain a huge variety of
 *   configuration options, they can be fussy and require time to get right.
 *   theia is a front-end tool for matching background colors and font colors.
 *
 *   theia will specifically handle the following...
 *      -- reading scheme file to get
 *      -- presets for transparent background colors
 *      -- interactive adjustment to background color
 *      -- presets for eterm font colors (16 color mode)
 *      -- showing changes to backgrounds and fonts together for testing
 *
 *   thea will not handle...
 *      -- writing updates to the theme preset file
 *      -- interactive font color adjustments beyond presets
 *
 *   AS ALWAYS, there are many stable, accepted, existing programs that have
 *   been built by better programmers and are likely superior in speed, size,
 *   capability, and reliability; BUT, i would not have learned nearly as much
 *   using them, so i follow the adage..
 *
 *   THE UNDERLYING IDEA is to use this build process to learn new programming
 *   capabilities and put additional pressure on me to improve my standards
 *   maintenance, and coding environment.  just using programs and ideas does
 *   not lead to understanding -- so get in there and get messy ;
 *
 */
/*===[[ NEXT STEPS ]]========================================================*/

/*   -- inventory of color schemes
 *   -- add eterm logic
 *   -- add interactive eterm color selection
 *   -- save font color scheme to the environment
 *   -- save eterm background color to the environment
 *
 */




/*===[[ STANDARD C LIBRARIES ]]===============================================*/
#include    <stdio.h>        /* C_ANSI : strcpy, strlen, strchr, strcmp, ...  */
#include    <string.h>       /* C_ANSI : printf, snprintf, fgets, fopen, ...  */
#include    <stdlib.h>       /* C_ANSI : exit                                 */
#include    <fcntl.h>        /* clibc  standard file control             */
#include    <math.h>         /*                                          */
#include    <time.h>         /* for nanosleep                            */
#include    <sys/time.h>     /* for timespec                             */

/*===[[ DE-FACTO STANDARD LIBRARIES ]]========================================*/
#include    <ncurses.h>      /* CURSES : mvprintw, refresh, getch, ...        */

/*---(custom core)-----------------------*/
#include    <yURG.h>              /* heatherly urgent processing              */
#include    <yLOG.h>              /* heatherly program logging                */
#include    <yENV.h>
#include    <yCONV.h>             /* human-accessable number formats          */
#include    <ySTR.h>              /* heatherly string processing              */
#include    <yEXEC.h>        /* CUSTOM : heatherly process execution          */
#include    <yDLST_solo.h>
#include    <yX11.h>



/*===[[ WORKING FILES ]]======================================================*/
/*········´ ´··········production·´ ´·········································*/
#define     THEIA_CONFIG            "/etc/theia.conf"
#define     THEIA_RUNTIME           "/var/run/theia.ttys"
#define     THEIA_FIFO              "/dev/theia.fifo"
/*········´ ´········unit-testing·´ ´·········································*/
#define     THEIA_UCONFIG           "/tmp/theia_unit.conf"
#define     THEIA_URUNTIME          "/tmp/theia_unit.ttys"
#define     THEIA_UFIFO             "/dev/theia_unit.fifo"
/*········´ ´················DONE·´ ´·········································*/



typedef struct timespec  tTSPEC;


#define     MAX_FORE        200
#define     MAX_ENTRIES      18

typedef     struct cFORE    tFORE;
struct cFORE {
   char        fg_abbr     [LEN_SHORT];
   char        fg_name     [LEN_LABEL];
   char        fg_style;
   int         fg_hex      [MAX_ENTRIES][LEN_TERSE];
   int         fg_value    [MAX_ENTRIES];
};
extern tFORE  G_fores     [MAX_FORE];
extern int    G_nfore;
extern int    G_cfore;



#define     MAX_BACK         200
typedef     struct cBACK     tBACK;
struct cBACK {
   char        bg_abbr     [LEN_SHORT];    /* 1-2 char, e.g., "p" for purple or "p-" for darker purple */
   char        bg_terse    [LEN_TERSE];    /* 5-6 char, e.g., "p_pur" or "p_pur-"                      */
   char        bg_name     [LEN_LABEL];    /* <20 char, e.g., "purple" or "purple (darker)"            */
   char        bg_hex      [LEN_TERSE];    /*   7 char, e.g., "õ490099" or "õ3f0066"                   */
   int         bg_value;                   /* bg_hex converted into an integer                          */
};
extern tBACK  G_backs     [MAX_BACK];
extern int    G_nback;
extern int    G_cback;



typedef     struct cRUN  tRUN;
#define     MAX_RUN     400

   /*> "end-of-data.  fatto, completare, finito, morto, sepolta, y la signora grassa sta cantando.   <*/

struct cRUN {
   /*---(theia master)------*/
   char        ru_hint     [LEN_SHORT];     /* two-letter hint code           */
   long        ru_winid;                    /* window reference number        */
   char        ru_hex      [LEN_LABEL];     /* winid as hex                   */
   char        ru_back     [LEN_TERSE];     /* background terse name          */
   char        ru_fore     [LEN_TERSE];     /* foreground refno               */
   /*---(yEXEC)-------------*/
   int         ru_eterm;                    /* owning eterm pid               */
   int         ru_bash;                     /* eterms top bash process        */
   int         ru_use;                      /* current using pid              */
   char        ru_lvl;                      /* levels down to using process   */
   char        ru_tty      [LEN_LABEL];     /* tty assigned to eterm          */
   char        ru_pubname  [LEN_LABEL];     /* current pid executable name    */
   char        ru_cmdline  [LEN_RECD];      /* current pid cmdline            */
   char        ru_type;                     /* window use based on title      */
   char        ru_purpose  [LEN_LABEL];     /* classified by theia            */
   /*---(yX11)--------------*/
   char        ru_desk;                     /* which desktop                  */
   short       ru_left;                     /* upper left                     */
   short       ru_topp;                     /* upper top                      */
   char        ru_scrn;                     /* which display (top/bottom)     */
   char        ru_locn;                     /* standard screen location       */
   short       ru_wide;                     /* full width                     */
   short       ru_tall;                     /* full height                    */
   char        ru_size;                     /* standard sizing                */
   char        ru_title    [LEN_HUND];      /* current window title           */
   /*---(internal)----------*/
   char        ru_verified;                 /* yEXEC confirmed existance      */
   /*---(done)--------------*/
};
extern tRUN   G_runs    [MAX_RUN];
extern int    G_nrun;
extern int    G_crun;

#define     FILE_FIFO      "/dev/theia.fifo"

typedef    struct cACCESSOR  tACCESSOR;
struct cACCESSOR {
   /*---(arguments)------------*/
   char        my_identify;
   char        my_back_act    [LEN_TERSE];
   char        my_back_req    [LEN_TERSE];
   char        my_fore_act    [LEN_SHORT];
   char        my_fore_req    [LEN_SHORT];
   char        my_report;
   char        my_here;
   char        my_shortcut    [LEN_LABEL];
   /*> float       my_scale;                                                          <*/
   /*> char        my_ygrid;                                                          <*/
   /*> char        my_xgrid;                                                          <*/
   /*> char        my_range;                                                          <*/
   /*> char        my_list;                                                           <*/
   /*> char        my_extra;                                                          <*/
   /*---(files)----------------*/
   /*> int         my_custom;                                                         <*/
   /*> int         my_theme;                                                          <*/
   int         my_eterm;
   char        my_desk;
   long        my_winid;
   /*---(files)----------------*/
};
extern tACCESSOR MY;

extern char  unit_answer     [LEN_RECD];
extern char  G_print         [LEN_RECD];

char       *ySTR_trim          (char *a_source, char a_mode);
#define     ySTR_HEAD      'h'
#define     ySTR_TAIL      't'
#define     ySTR_BOTH      'b'
#define     ySTR_EVERY     'e'
#define     ySTR_COMPRESS  'c'


/*---(support)--------------*/
char*       PROG_version            (void);
/*---(preinit)--------------*/
char        PROG__header            (void);
char        PROG_debugging          (int a_argc, char *a_argv []);
/*---(startup)--------------*/
char        PROG__init              (int a_argc, char *a_argv []);
char        PROG__args              (int a_argc, char *a_argv []);
char        PROG__begin             (void);
char        PROG_startup            (int a_argc, char *a_argv []);
/*---(execution)------------*/
char        PROG_dawn               (void);
char        PROG_pseudo             (int a_argc, char *a_argv []);
char        PROG_dusk               (void);
/*---(shutdown)-------------*/
char        PROG__end               (void);
char        PROG_shutdown           (void);
/*---(done)-----------------*/


char        CONF_read               (char a_file [LEN_PATH]);



/*===[[ theia_base.c ]]=============(14)======================================*/
/*········´ ´·····················´ ´·········································*/
char        BASE_singular           (void);
char        BASE_term_type          (void);
char        BASE_eterm_identify     (char a_real);
/*········´ ´················DONE·´ ´·········································*/


/*===[[ theia_back.c ]]=============(14)======================================*/
/*········´ ´·············program·´ ´·········································*/
char        BACK__purge             (void);
char        BACK_init               (void);
char        BACK_wrap               (void);
/*········´ ´··············search·´ ´·········································*/
short       BACK_count              (void);
short       BACK__search            (char a_type, char a_abbr [LEN_SHORT], char a_dir, char a_terse [LEN_TERSE], char r_abbr [LEN_SHORT], char r_terse [LEN_TERSE], char r_name [LEN_LABEL], char r_hex [LEN_TERSE], int *r_value, char d_entry [LEN_HUND]);
short       BACK_by_abbr            (char a_abbr [LEN_SHORT], char r_terse [LEN_TERSE], char r_name [LEN_LABEL], char r_hex [LEN_TERSE], int *r_value, char d_entry [LEN_HUND]);
char*       BACK_by_abbr_direct     (char a_abbr [LEN_SHORT]);
short       BACK_by_terse           (char a_terse [LEN_TERSE], char r_abbr [LEN_SHORT], char r_name [LEN_LABEL], char r_hex [LEN_TERSE], int *r_value, char d_entry [LEN_HUND]);
short       BACK_by_cursor          (char a_dir, char r_abbr [LEN_SHORT], char r_terse [LEN_TERSE], char r_name [LEN_LABEL], char r_hex [LEN_TERSE], int *r_value, char d_entry [LEN_HUND]);
char*       BACK_by_cursor_direct   (char a_dir);
/*········´ ´··············create·´ ´·········································*/
char        BACK_handler            (char a_recd [LEN_RECD]);
/*········´ ´·············setting·´ ´·········································*/
char        BACK_set                (char a_abbr [LEN_SHORT], char a_terse [LEN_TERSE]);
char        BACK_check              (char r_abbr [LEN_SHORT]);
/*········´ ´···········reporting·´ ´·········································*/
char*       BACK__entry             (int n);
char        BACK_report             (char a_file [LEN_PATH]);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ theia_fore.c ]]=============(14)======================================*/
/*········´ ´·············program·´ ´·········································*/
char        FORE__purge             (void);
char        FORE_init               (void);
char        FORE_wrap               (void);
/*········´ ´··············search·´ ´·········································*/
short       FORE_count              (void);
short       FORE__search            (char a_abbr [LEN_SHORT], char a_dir, char a_code, char r_abbr [LEN_SHORT], char r_name [LEN_LABEL], char *r_style, char r_hex [LEN_TERSE], int *r_value, char d_entry [LEN_HUND]);
short       FORE_by_abbr            (char a_abbr [LEN_SHORT], char a_code, char r_name [LEN_LABEL], char *r_style, char r_hex [LEN_TERSE], int *r_value, char d_entry [LEN_RECD]);
char*       FORE_by_abbr_direct     (char a_abbr [LEN_SHORT]);
short       FORE_by_cursor          (char a_dir, char a_code, char r_abbr [LEN_SHORT], char r_name [LEN_LABEL], char *r_style, char r_hex [LEN_TERSE], int *r_value, char d_entry [LEN_RECD]);
char*       FORE_by_cursor_direct   (char a_dir);
/*········´ ´··············create·´ ´·········································*/
char        FORE_handler            (char a_recd [LEN_RECD]);
/*········´ ´·············setting·´ ´·········································*/
char        FORE_set                (char a_abbr [LEN_SHORT]);
char        FORE_check              (char r_abbr [LEN_SHORT]);
/*········´ ´···········reporting·´ ´·········································*/
char*       FORE__entry             (int n);
char        FORE_report             (char a_file [LEN_PATH]);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ theia_run.c ]]==============(10)======================================*/
/*········´ ´·············program·´ ´·········································*/
char        RUN_clear               (int i);
char        RUN__purge              (void);
char        RUN_init                (void);
char        RUN_reinit              (void);
char        RUN_wrap                (void);
/*········´ ´··············search·´ ´·········································*/
short       RUN_count               (void);
short       RUN__search             (char a_type, char a_dir, int a_eterm, long a_winid, char a_purpose [LEN_LABEL], char a_hint [LEN_TERSE], long *r_winid, char r_back [LEN_TERSE], char r_fore [LEN_SHORT], int *r_eterm, char d_entry [LEN_HALF]);
short       RUN_by_cursor           (char a_dir, long *r_winid, char r_back [LEN_TERSE], char r_fore [LEN_SHORT], int *r_eterm, char d_entry [LEN_HALF]);
char*       RUN_by_cursor_direct    (char a_dir);
short       RUN_by_eterm            (int a_eterm, long *r_winid, char r_back [LEN_TERSE], char r_fore [LEN_SHORT], char d_entry [LEN_HALF]);
short       RUN_by_winid            (long a_winid, char r_back [LEN_TERSE], char r_fore [LEN_SHORT], int *r_eterm, char d_entry [LEN_HALF]);
short       RUN_by_purpose          (char a_purpose [LEN_LABEL], long *r_winid, char r_back [LEN_TERSE], char r_fore [LEN_SHORT], int *r_eterm, char d_entry [LEN_HALF]);
short       RUN_by_hint             (char a_hint [LEN_SHORT], long *r_winid, char r_back [LEN_TERSE], char r_fore [LEN_SHORT], int *r_eterm, char d_entry [LEN_HALF]);
/*········´ ´··············create·´ ´·········································*/
char        RUN_add_yexec           (int a_rpid, long a_winid, char a_tty [LEN_LABEL], int a_bash, char a_lvl, int a_use, char a_pubname [LEN_LABEL], char a_cmdline [LEN_RECD], char a_type, char a_purpose [LEN_LABEL]);
char        RUN_add_colors          (char a_force, int a_rpid, char a_theia_bg [LEN_TERSE], char a_theia_fg [LEN_SHORT]);
char        RUN_add_yx11            (int a_rpid, char a_desk, short a_left, short a_topp, char a_scrn, char a_locn, short a_wide, short a_tall, char a_size, char a_title [LEN_HUND]);
/*········´ ´···········reporting·´ ´·········································*/
char*       RUN__entry              (char a_type, int n);
char*       RUN_titles              (void);
char*       RUN_empty               (void);
char*       RUN_entry               (int n);
/*········´ ´················exim·´ ´·········································*/
char        RUN_handler             (char a_match, char a_recd [LEN_RECD]);
char        RUN_read                (char a_file [LEN_PATH]);
char        RUN_write               (char a_real);
/*········´ ´················DONE·´ ´·········································*/




/*===[[ theia_yEXEC.c ]]============(·3)======================================*/
/*········´ ´···········inventory·´ ´·········································*/
char        YEXEC__classify         (char a_pubname [LEN_LABEL], char a_cmdline [LEN_RECD], char *r_type, char r_purpose [LEN_LABEL]);
char        YEXEC__inventory        (int a_rpid, char a_pubname [LEN_TITLE], char a_cmdline [LEN_RECD], char a_state, int a_ppid);
char        YEXEC_inventory         (void);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ theia_yEXEC.c ]]============(·1)======================================*/
/*········´ ´···········inventory·´ ´·········································*/
char        YX11_gather             (void);
/*········´ ´················DONE·´ ´·········································*/



char*       BACK__unit              (char *a_question, int n);
char*       FORE__unit              (char *a_question, int n);


/*===[[ theia_run.c ]]========================================================*/
/*345678901-12345678901-12345678901-12345678901-12345678901-12345678901-123456*/
/*---(program)--------------*/
/*---(search)---------------*/
char        RUN_by_sticky           (char a_ref [LEN_LABEL]);
/*---(create)---------------*/
/*---(exim)-----------------*/
char        RUN__add_eterm          (int a_rpid, cchar a_pubname [LEN_LABEL], cchar a_cmdline [LEN_RECD], cchar a_state, int a_ppid);
char        RUN__read               (char a_unit, cchar a_name [LEN_PATH]);
char        RUN__classify           (cchar a_title [LEN_HUND], cchar a_pubname [LEN_LABEL], cchar a_cmdline [LEN_RECD], cchar a_note [LEN_LABEL]);
/*> char        RUN_gather              (void);                                       <*/
/*---(unittest)-------------*/
char        RUN__unit_force         (int a_eterm, char a_hint [LEN_SHORT], char a_back [LEN_TERSE], char a_fore [LEN_TERSE], char a_hex [LEN_TERSE], char a_terse [LEN_LABEL]);
char*       RUN__unit               (char *a_question, int n);
/*---(done)-----------------*/







/*===[[ theia_fifo.c ]]=======================================================*/
/*345678901-12345678901-12345678901-12345678901-12345678901-12345678901-123456*/
/*---(search)---------------*/
/*> char        FIFO_by_stack           (char a_stack);                               <*/
/*---(reorder)--------------*/
/*> char        FIFO__current           (cchar a_hex [LEN_LABEL]);                    <*/
/*---(listen)---------------*/
/*> char        FIFO__listener          (cchar a_recd [LEN_RECD]);                    <*/
/*> char        FIFO_listen             (cchar a_name [LEN_PATH]);                    <*/
/*> char        FIFO_eater              (cchar a_name [LEN_PATH]);                    <*/
/*---(done)-----------------*/



/*> char        PAGE__init              (void);                                                                                                                    <* 
 *> char        PAGE__scaler            (float a_scale);                                                                                                           <* 
 *> char        PAGE__single            (char a_type, short a_wide, char a_prefix [LEN_TERSE], char a_single [LEN_FULL], char a_break [LEN_TERSE]);                <* 
 *> char        PAGE__line              (char x_grid, cchar a_prefix [LEN_TERSE], cchar a_single [LEN_FULL], cchar a_break [LEN_TERSE], char r_desk [LEN_FULL]);   <* 
 *> char        PAGE__block             (short x_offset, char x_grid, short a_wide, short a_tall);                                                                 <* 
 *> char        PAGE_single             (void);                                                                                                                    <* 
 *> char        PAGE_multi              (void);                                                                                                                    <* 
 *> char*       PAGE__unit              (char *a_question, int n);                                                                                                 <*/

#endif
/*===============================[[ end code ]]===============================*/
