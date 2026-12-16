

/*===[[ unit_head ]]==========================================================*/
/*········´ ´··········end-points·´ ´·········································*/
char        PROG__unit_quiet        (void);
char        PROG__unit_loud         (void);
char        PROG__unit_end          (void);
/*········´ ´·············string·´ ´·········································*/
char        PROG_pseudo_string      (char a_type, char a_string [LEN_FULL]);
/*········´ ´··············helper·´ ´·········································*/
char*       PROG__unit_title        (void);
char        BACK__unit_force        (char a_abbr [LEN_TERSE], char a_terse [LEN_TERSE], char a_name [LEN_LABEL], char a_hex [LEN_TERSE]);
char        RUN__unit_force         (int a_eterm, char a_back [LEN_TERSE], char a_fore [LEN_TERSE], char a_hex [LEN_TERSE], char a_terse [LEN_LABEL]);
/*········´ ´················DONE·´ ´·········································*/




