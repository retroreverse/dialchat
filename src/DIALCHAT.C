/****************************************************************************/
/*     File: DIALCHAT.C                                                     */
/*  Purpose: DialChat - multi-channel teleconference with bulletin boards   */
/****************************************************************************/

#ifdef GCWINNT
#include <direct.h>
#include "gcomm.h"
#include "gme.h"
#include "majorbbs.h"
#include "fsdbbs.h"
#include "dialmsg.h"
#else
#include <dir.h>
#endif
#include "dialchat.h"

#ifdef GCWINNT
static GBOOL logon(void);
static GBOOL input_line(void);
#else
static int logon(void);
static int input_line(void);
#endif
static void status_input(void);
static void hangup(void);
static void delete_account(char *userid);
static void shutdown(void);
static int global_command(void);
static void list_sex(int girls);
static void every_2seconds(void);
static char *hdl_color(void);
static char *talk_hdr(void);
static char *talk_msg(void);
static char *private_hdr(void);
static char *private_msg(void);
static char *system_hdr(void);
static char *system_msg(void);
static char *board_hdr(void);
static char *board_msg(void);
static char *watch_hdr(void);
static char *watch_msg(void);
static char *action_hdr(void);
static char *action_msg(void);
static char *chix_command(void);
static char *guys_command(void);
char *scan_command(void);
static char talk_key(int unum, int c);
static char chat_key(int unum, int c);
static void list_users(int chan);
static char *find_user(char *text, int *unum, int *found);
static int is_member(void);
static void set_handle(int unum, char *handle);
static char *handle_for(int unum, int other);
#ifdef GCWINNT
static int has_control(UCHAR *text);
static int has_special(UCHAR *text);
#else
static int has_control(unsigned char *text);
static int has_special(unsigned char *text);
#endif
static int color_length(char *text);
#ifdef GCWINNT
static void plain_text(UCHAR *from, char *to);
#else
static void plain_text(unsigned char *from, char *to);
#endif
static void strip_colors(char *from, char *to);
#ifdef GCWINNT
static char *with_commas(ULONG number);
#else
static char *with_commas(unsigned long number);
#endif
static void carets(char *text);
static void set_command(void);
#ifdef GCWINNT
static void set_flag(USHORT flag, int onmsg, int offmsg);
#else
static void set_flag(unsigned flag, int onmsg, int offmsg);
#endif
static void leave(void);
static int count_channel(int chan);
static int count_users(void);
static int not_moderator(void);
static int not_allowed(void);
static void move_user(int unum, int chan);
#ifdef GCWINNT
static void join_channel(SHORT chan);
static int find_channel(SHORT *chan, int tell);
#else
static void join_channel(int chan);
static int find_channel(int *chan, int tell);
#endif
static void save_user(void);
static void come_back(void);
#ifdef GCWINNT
static SHORT slot_done(SHORT save);
static SHORT text_done(SHORT save);
static void select_board(SHORT board);
static int find_board(SHORT *board, int tell);
#else
static int slot_done(int save);
static void select_board(int board);
static int find_board(int *board, int tell);
#endif
static int read_message(int number);
static void read_new(void);
#ifdef GCWINNT
static SHORT count_new(void);
#else
static int count_new(void);
#endif
static void delete_message(int number);
static void clean_board(void);
static int check_set(int field, char *answer);
#ifdef GCWINNT
static void set_done(SHORT save);
static void color_done(SHORT save);
#else
static void set_done(int save);
static void color_done(int save);
#endif
static int check_board(int field, char *answer);
#ifdef GCWINNT
static void board_done(SHORT save);
#else
static void board_done(int save);
#endif
static int check_channel(int field, char *answer);
#ifdef GCWINNT
static void channel_done(SHORT save);
#else
static void channel_done(int save);
#endif
static void send_private(int unum, char *text);
static void tell_user(int msgnum, int unum, char *text1, char *text2, char *text3);
#ifdef GCWINNT
static void tell_all(UCHAR who, UCHAR from, int msgnum, char full, int unum, char *text1, char *text2);
#else
static void tell_all(unsigned char who, unsigned char from, int msgnum, char full, int unum, char *text1, char *text2);
#endif
static void tell_channel(int chan, int msgnum, int except, char *text1, char *text2, char *text3);
static void action_menu(void);
static void action_prompt(void);
static void action_command(void);
static void action_edit(void);
static void action_delete(void);
static void action_sure(void);
#ifdef GCWINNT
static void action_done(SHORT save);
#else
static void action_done(int save);
#endif
static int check_action(int field, char *answer);
static void action_text(char *to, char *from, int you);
static void list_actions(void);
static void sort_actions(void);
static void edit_config(void);
static int check_config(int field, char *answer);
#ifdef GCWINNT
static void config_done(SHORT save);
static void words_done(SHORT save);
#else
static void config_done(int save);
static void words_done(int save);
#endif
static void start_chat(int unum);
static void end_chat(int unum);
static void load_phrases(void);

#ifdef GCWINNT
char version[] = "DialChat! 2.6a"; /* Release text displayed by the module. */
static UCHAR ticks = 0; /* Timer callback counter. */
#else
char version[] = "DialChat! 2.6"; /* Release text displayed by the module. */
static unsigned char ticks = 0; /* Timer callback counter. */
#endif
static char line_command[] = "/line"; /* Command prefix used for line-number lookups. */
static int textusn = 0; /* Channel whose palette is used when formatting output. */
static char *ansi[] = { /* ANSI escape sequences in internal color order. */
    "\33[0;30m", "\33[0;34m", "\33[0;32m", "\33[0;36m", "\33[0;31m", "\33[0;35m", "\33[0;33m", "\33[0;37m",
    "\33[1;30m", "\33[1;34m", "\33[1;32m", "\33[1;36m", "\33[1;31m", "\33[1;35m", "\33[1;33m", "\33[1;37m"};
static char *picked[] = { /* Display labels with the corresponding ANSI colors. */
    "\33[0;30mBLACK", "\33[0;31mRED", "\33[0;32mGREEN", "\33[0;33mBROWN",
    "\33[0;34mBLUE", "\33[0;35mMAGENTA", "\33[0;36mCYAN", "\33[0;37mGRAY",
    "\33[1;30mMD.GRAY", "\33[1;31mLT.RED", "\33[1;32mLT.GREEN", "\33[1;33mYELLOW",
    "\33[1;34mLT.BLUE", "\33[1;35mPINK", "\33[1;36mLT.CYAN", "\33[1;37mWHITE"};
static char set_fmt[] = /* Initial values for the user settings editor. */
    "DBLSPC=%s%cBEEPPR=%s%cOKCHAT=%s%cECHOON=%s%cLINNUM=%s%cEXTCLR=%s%c"
    "ACTION=%s%cLONLOF=%s%cLGNCHN=%s%cENTCMD=%s%cPROMPT=%s%cHELLO=%s%cBYEBYE=%s%c";
static char set_spec[] = /* Fields and choices for the user settings editor. */
    "DBLSPC(ALT=OFF ALT=ON MULTICHOICE) BEEPPR(ALT=OFF ALT=ON MULTICHOICE) "
    "OKCHAT(ALT=OFF ALT=ON MULTICHOICE) ECHOON(ALT=OFF ALT=ON MULTICHOICE) "
    "LINNUM(ALT=OFF ALT=ON MULTICHOICE) EXTCLR(ALT=OFF ALT=ON MULTICHOICE) "
    "ACTION(ALT=OFF ALT=ON MULTICHOICE) LONLOF(ALT=OFF ALT=ON MULTICHOICE) LGNCHN "
    "ENTCMD PROMPT HELLO(MIN=1) BYEBYE(MIN=1) DONE(ALT=SAVE ALT=EDIT ALT=QUIT "
    "MULTICHOICE)";
static char color_fmt[] = /* Initial values for the color settings editor. */
    "HDL=%s%cTLKHDL=%s%cTLKMSG=%s%cPRIHDL=%s%cPRIMSG=%s%cSYSHDR=%s%cSYSMSG=%s%c"
    "BULHDR=%s%cBULMSG=%s%cWATHDL=%s%cWATMSG=%s%cACTHDR=%s%cACTMSG=%s%cYOURS=%s%c"
    "THEIRS=%s%c";
static char *color_names[] = { /* Palette names in internal color order. */
    "", "BLUE", "GREEN", "CYAN", "RED", "MAGENTA", "BROWN", "GRAY",
    "MED.GRAY", "LT.BLUE", "LT.GREEN", "LT.CYAN", "LT.RED", "PINK", "YELLOW", "WHITE"};
static char color_spec[] = /* Fields and choices for the color settings editor. */
    "HDL(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED ALT=MAGENTA ALT=BROWN ALT=GRAY "
    "ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN ALT=LT.CYAN ALT=LT.RED ALT=PINK "
    "ALT=YELLOW ALT=WHITE MULTICHOICE) TLKHDL(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED "
    "ALT=MAGENTA ALT=BROWN ALT=GRAY ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN "
    "ALT=LT.CYAN ALT=LT.RED ALT=PINK ALT=YELLOW ALT=WHITE MULTICHOICE) "
    "TLKMSG(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED ALT=MAGENTA ALT=BROWN ALT=GRAY "
    "ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN ALT=LT.CYAN ALT=LT.RED ALT=PINK "
    "ALT=YELLOW ALT=WHITE MULTICHOICE) PRIHDL(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED "
    "ALT=MAGENTA ALT=BROWN ALT=GRAY ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN "
    "ALT=LT.CYAN ALT=LT.RED ALT=PINK ALT=YELLOW ALT=WHITE MULTICHOICE) "
    "PRIMSG(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED ALT=MAGENTA ALT=BROWN ALT=GRAY "
    "ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN ALT=LT.CYAN ALT=LT.RED ALT=PINK "
    "ALT=YELLOW ALT=WHITE MULTICHOICE) SYSHDR(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED "
    "ALT=MAGENTA ALT=BROWN ALT=GRAY ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN "
    "ALT=LT.CYAN ALT=LT.RED ALT=PINK ALT=YELLOW ALT=WHITE MULTICHOICE) "
    "SYSMSG(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED ALT=MAGENTA ALT=BROWN ALT=GRAY "
    "ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN ALT=LT.CYAN ALT=LT.RED ALT=PINK "
    "ALT=YELLOW ALT=WHITE MULTICHOICE) BULHDR(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED "
    "ALT=MAGENTA ALT=BROWN ALT=GRAY ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN "
    "ALT=LT.CYAN ALT=LT.RED ALT=PINK ALT=YELLOW ALT=WHITE MULTICHOICE) "
    "BULMSG(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED ALT=MAGENTA ALT=BROWN ALT=GRAY "
    "ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN ALT=LT.CYAN ALT=LT.RED ALT=PINK "
    "ALT=YELLOW ALT=WHITE MULTICHOICE) WATHDL(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED "
    "ALT=MAGENTA ALT=BROWN ALT=GRAY ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN "
    "ALT=LT.CYAN ALT=LT.RED ALT=PINK ALT=YELLOW ALT=WHITE MULTICHOICE) "
    "WATMSG(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED ALT=MAGENTA ALT=BROWN ALT=GRAY "
    "ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN ALT=LT.CYAN ALT=LT.RED ALT=PINK "
    "ALT=YELLOW ALT=WHITE MULTICHOICE) ACTHDR(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED "
    "ALT=MAGENTA ALT=BROWN ALT=GRAY ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN "
    "ALT=LT.CYAN ALT=LT.RED ALT=PINK ALT=YELLOW ALT=WHITE MULTICHOICE) "
    "ACTMSG(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED ALT=MAGENTA ALT=BROWN ALT=GRAY "
    "ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN ALT=LT.CYAN ALT=LT.RED ALT=PINK "
    "ALT=YELLOW ALT=WHITE MULTICHOICE) YOURS(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED "
    "ALT=MAGENTA ALT=BROWN ALT=GRAY ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN "
    "ALT=LT.CYAN ALT=LT.RED ALT=PINK ALT=YELLOW ALT=WHITE MULTICHOICE) "
    "THEIRS(ALT=BLUE ALT=GREEN ALT=CYAN ALT=RED ALT=MAGENTA ALT=BROWN ALT=GRAY "
    "ALT=MED.GRAY ALT=LT.BLUE ALT=LT.GREEN ALT=LT.CYAN ALT=LT.RED ALT=PINK "
    "ALT=YELLOW ALT=WHITE MULTICHOICE) DONE(ALT=SAVE ALT=EDIT ALT=QUIT "
    "MULTICHOICE)";
static char action_fmt[] = /* Initial values for the action editor. */
    "NAME=%s%cKEY=%s%cTARG=%s%cRESP=%s%cTARGNO=%s%cRESPNO=%s%c";
static char action_spec[] = /* Fields and validation rules for the action editor. */
    "NAME(MIN=3 NOSPACES) KEY TARG(MIN=1) RESP(MIN=1) TARGNO(MIN=1) RESPNO(MIN=1) "
    "DONE(ALT=SAVE ALT=EDIT ALT=QUIT MULTICHOICE)";
static char board_fmt[] = /* Initial values for the bulletin board editor. */
    "BNAME=%s%cBTOP=%s%cBKEY=%s%cBMOD=%s%cBMAX=%d%c";
static char board_spec[] = /* Fields and validation rules for the bulletin board editor. */
    "BNAME(MIN=1 NOSPACES) BTOP BKEY BMOD BMAX(MIN=10 MAX=899) DONE(ALT=SAVE "
    "ALT=EDIT ALT=QUIT MULTICHOICE)";
static char channel_fmt[] = /* Initial values for the channel editor. */
    "PNAME=%s%cPTOP=%s%cPKEY=%s%c";
static char channel_spec[] = /* Fields and validation rules for the channel editor. */
    "PNAME(MIN=1 NOSPACES) PTOP PKEY DONE(ALT=SAVE ALT=EDIT ALT=QUIT MULTICHOICE)";
static char word_fmt[] = /* Initial values for the restricted-word editor. */
    "ND=%s%cD0=%s%cD1=%s%cD2=%s%cD3=%s%cD4=%s%cD5=%s%cD6=%s%cD7=%s%cD8=%s%c"
    "D9=%s%c";
static char word_spec[] = /* Fields for the restricted-word editor. */
    "ND D0 D1 D2 D3 D4 D5 D6 D7 D8 D9 DONE(ALT=SAVE ALT=EDIT ALT=QUIT "
    "MULTICHOICE)";
static char config_fmt[] = /* Initial values for the operator configuration editor. */
    "ACTCODE=%s%cSYSKEY=%s%cNMLKEY=%s%cIDTKEY=%s%cGLOCMD=%s%cCHXCMD=%s%c"
    "GUYCMD=%s%cDMOLFT=%s%cDMORGT=%s%cNMLLFT=%s%cNMLRGT=%s%cSYSLFT=%s%c"
    "SYSRGT=%s%cDMOCAR=%d%cNMLCAR=%d%cDMOLIN=%d%cNMLLIN=%d%cENBLTIM=%s%c"
    "DMOTIM=%d%cLOGGING=%s%cGAKEY=%s%c";
static char config_spec[] = /* Fields and validation rules for the operator configuration editor. */
    "ACTCODE SYSKEY(MIN=1) NMLKEY IDTKEY GLOCMD(MIN=2 NOSPACES) CHXCMD(MIN=2 "
    "NOSPACES) GUYCMD(MIN=2 NOSPACES) DMOLFT DMORGT NMLLFT NMLRGT SYSLFT SYSRGT "
    "DMOCAR(MIN=0 MAX=255) NMLCAR(MIN=0 MAX=255) DMOLIN(MIN=2 MAX=255) "
    "NMLLIN(MIN=2 MAX=255) ENBLTIM(ALT=NO ALT=YES MULTICHOICE) DMOTIM(MIN=60 "
    "MAX=30000) LOGGING(ALT=NO ALT=YES MULTICHOICE) GAKEY DONE(ALT=SAVE ALT=QUIT "
    "ALT=EDIT MULTICHOICE)";
static struct module dialchat = {
    "", logon, input_line, status_input, NULL, NULL, hangup, NULL, delete_account, shutdown};

char *phrases; /* Translation phrases loaded from DIALCHAT.XLT. */
struct config_rec config; /* Persisted settings and defaults for new users. */
struct channel_rec *channels; /* Records indexed by discussion channel. */
static struct channel_rec *channel_ptr;
static char *actions; /* In-memory list of action names. */
#ifdef GCWINNT
static UCHAR bad_codes; /* Count of failed registration checks. */
static UCHAR chat_status; /* Module-wide ST* status flags. */
static UCHAR nactions; /* Number of known chat actions. */
#else
static unsigned char bad_codes; /* Count of failed registration checks. */
static unsigned char chat_status; /* Module-wide ST* status flags. */
static unsigned char nactions; /* Number of known chat actions. */
#endif
static char scratch[256]; /* Shared work buffer for text formatting. */
static char *aborted; /* Message sent when the user aborts a listing. */
#ifdef GCWINNT
static ULONG *usrflg; /* Per-channel UF* session flags. */
#else
static unsigned *usrflg; /* Per-channel UF* session flags. */
#endif
static int dialstt; /* Host state number assigned to DialChat. */
static struct stats totals;
static struct board_rec *boards;
static struct board_rec *board_ptr;
static struct prev_rec *previous;
#ifdef GCWINNT
static HMCVFILE dialmb; /* Handle for the DialChat message catalog. */
static DFAFILE *dfaSpare;                       /* never used */
static DFAFILE *dfaChat; /* Handle for saved DialChat preferences. */
static DFAFILE *dfaBB; /* Handle for bulletin messages. */
static DFAFILE *dfaAct; /* Handle for action definitions. */
#else
static FILE *dialmb; /* Handle for the DialChat message catalog. */
static BTVFILE *dfaSpare;                       /* never used */
static BTVFILE *dfaChat; /* Handle for saved DialChat preferences. */
static BTVFILE *dfaBB; /* Handle for bulletin messages. */
static BTVFILE *dfaAct; /* Handle for action definitions. */
#endif

/* Test whether a channel is in the teleconference conversation state. */
static int is_talking(int unum)
{
#ifdef GCWINNT
  return usroff(unum)->state == dialstt && usroff(unum)->substt > SUBCHAT ? 1 : 0;
#else
  return user[unum].state == dialstt && user[unum].substt > SUBCHAT ? 1 : 0;
#endif
}

/* Check whether the user is currently inside DialChat. */
static int is_here(int unum)
{
#ifdef GCWINNT
  return usroff(unum)->state == dialstt && usroff(unum)->substt >= SUBCHAT ? 1 : 0;
#else
  return user[unum].state == dialstt && user[unum].substt >= SUBCHAT ? 1 : 0;
#endif
}

#include "ACTIVATE.C"

/* Register the module and load persisted configuration, channels, and actions. */
void EXPORT init__dialchat(void)
{
#ifdef GCWINNT
  UCHAR colors[20] = {CYAN, LTGREEN, LTCYAN, YELLOW, YELLOW, RED, WHITE, RED, WHITE, MDGRAY,
                      GRAY, RED, YELLOW, LTCYAN, LTGREEN, WHITE, WHITE, WHITE, WHITE, WHITE};
  char key[10];
#endif
  int i;
#ifndef GCWINNT
  char key[10];
  unsigned char colors[20] = {CYAN, LTGREEN, LTCYAN, YELLOW, YELLOW, RED, WHITE, RED, WHITE, MDGRAY,
                              GRAY, RED, YELLOW, LTCYAN, LTGREEN, WHITE, WHITE, WHITE, WHITE, WHITE};
#endif

  stzcpy(dialchat.descrp, gmdnam("DIALCHAT.MDF"), MNMSIZ);
  dialstt = register_module(&dialchat);
  dialmb = opnmsg("DIALCHAT.MCV");
#ifdef GCWINNT
  dfaChat = dfaOpen("DIALCHAT.DAT", 5005, NULL);
  dfaBB = dfaOpen("DIALBB.DAT", sizeof(struct msg_rec), NULL);
  dfaAct = dfaOpen("DIALACT.DAT", sizeof(struct action_rec), NULL);
#else
  dfaChat = opnbtv("DIALCHAT.DAT", 5002);
  dfaBB = opnbtv("DIALBB.DAT", sizeof(struct msg_rec));
  dfaAct = opnbtv("DIALACT.DAT", sizeof(struct action_rec));
#endif
  chat_status = STOPEN;
  usrnum = -1;
#ifdef GCWINNT
  dfaSetBlk(genbb);
  memset(&config, 0, sizeof(config));
#else
  setbtv(genbb);
  setmem(&config, sizeof(config), 0);
#endif
  stzcpy(config.userid, "Sysop", UIDSIZ);
  stzcpy(config.module_name, "DIALCHAT", 25);
#ifdef GCWINNT
  if (dfaAcqEQ(&config, &config, 0)) {
#else
  if (acqbtv(&config, &config, 0)) {
#endif
    if (check_code(config.actcod)) shocst("DialChat: Registered!", version);
    else {
      chat_status |= STDEMO;
      if (today() > config.demo_last) {
        config.demo_last = today();
        config.demo_days++;
#ifdef GCWINNT
        dfaUpdateV(&config, sizeof(config));
#else
        upvbtv(&config, sizeof(config));
#endif
      }
      if (cofdat(today()) - cofdat(config.demo_start) > 14 || config.demo_days > 14
          || today() < config.demo_start || today() < config.demo_last) {
        chat_status &= ~STOPEN;
        shocst("DialChat: DEMO EXPIRED!", "DialSoft - (201) 586-1550");
      }
      else shocst("DialChat: 14 Day demo!", "DialSoft - (201) 586-1550");
    }
  }
  else {
    chat_status |= STDEMO;
    shocst("DialChat: 14 Day demo!", "DialSoft - (201) 586-1550");
    config.demo_start = config.demo_last = today();
    config.demo_days = 1;
    config.options = OPTTIME;
    stzcpy(config.sysop_key, "SYSOP", 16);
    stzcpy(config.normal_key, "SYSOP", 16);
    stzcpy(config.idiot_key, "IDIOT", 16);
    stzcpy(config.action_key, "NORMAL", 16);
    stzcpy(config.scan_cmd, "/dial", 16);
    config.left[0] = '(';
    config.right[0] = ')';
    config.left[1] = '[';
    config.right[1] = ']';
    config.left[2] = '<';
    config.right[2] = '>';
    config.maxcar[0] = 3;
    config.maxcar[1] = 5;
    config.maxcar[2] = 100;
    config.maxlin[0] = 3;
    config.maxlin[1] = 5;
    config.maxlin[2] = 255;
    config.time_limit = 300;
    stzcpy(config.chix_cmd, "/chix", 16);
    stzcpy(config.guys_cmd, "/guyz", 16);
    stzcpy(config.enter, "/ss", 10);
    stzcpy(config.hello, "Hello everyone!", 60);
    stzcpy(config.byebye, "Seeya some other time!", 60);
    config.flags = SETDBL | SETCHAT | SETECHO | SETBEEP | SETACT | SETCLR | SETLON;
    for (i = 0; i < 20; i++) config.colors[i] = colors[i];
#ifdef GCWINNT
    dfaInsertV(&config, sizeof(config));
#else
    invbtv(&config, sizeof(config));
#endif
  }
#ifdef GCWINNT
  dfaRstBlk();
#else
  rstbtv();
#endif
  aborted = stgopt(INABTD);
#ifdef GCWINNT
  usrflg = (ULONG *)alczer(nterms * sizeof(ULONG));
#else
  usrflg = (unsigned *)alczer(nterms * sizeof(unsigned));
#endif
  channels = (struct channel_rec *)alczer(NCHANS * sizeof(struct channel_rec));
  boards = (struct board_rec *)alczer(NBOARDS * sizeof(struct board_rec));
  previous = (struct prev_rec *)alczer(NPREVS * sizeof(struct prev_rec));
  actions = alczer(257 * ACTSIZ);
  phrases = alczer(NXLATS * XLATSIZ);
  dclvda(sizeof(struct chat_vda));
  dclvda(fsdroom(FSDSET10, set_spec, 0));
  dclvda(fsdroom(FSDCLR10, color_spec, 0));
  dclvda(fsdroom(FSDACT10, action_spec, 0));
  dclvda(fsdroom(FSDBB10, board_spec, 0));
  dclvda(fsdroom(FSDPC10, channel_spec, 0));
  dclvda(fsdroom(CNF12, config_spec, 0));
  dclvda(fsdroom(FSDDW10, word_spec, 0));
  register_textvar("HDL", hdl_color);
  register_textvar("CHXCMD", chix_command);
  register_textvar("GUYCMD", guys_command);
  register_textvar("TLKHDL", talk_hdr);
  register_textvar("TLKMSG", talk_msg);
  register_textvar("PRIHDL", private_hdr);
  register_textvar("PRIMSG", private_msg);
  register_textvar("SYSHDR", system_hdr);
  register_textvar("SYSMSG", system_msg);
  register_textvar("BULHDR", board_hdr);
  register_textvar("BULMSG", board_msg);
  register_textvar("WATHDL", watch_hdr);
  register_textvar("WATMSG", watch_msg);
  register_textvar("ACTHDR", action_hdr);
  register_textvar("ACTMSG", action_msg);
  globalcmd(global_command);
  shocst("DialChat: Installing Channels", version);
#ifdef GCWINNT
  dfaSetBlk(dfaBB);
#else
  setbtv(dfaBB);
#endif
  key[1] = '\0';
  for (i = 0; i <= JAILCHN; i++) {
    channel_ptr = &channels[i];
    key[0] = 'a' + i;
#ifdef GCWINNT
    if (dfaAcqEQ(NULL, key, 0)) memmove(channel_ptr, dfaBB->data + 5, sizeof(struct channel_rec));
#else
    if (acqbtv(NULL, key, 0)) movmem(dfaBB->data + 5, channel_ptr, sizeof(struct channel_rec));
#endif
    else {
      stzcpy(channel_ptr->topic, "(public)", 41);
      channel_ptr->moderator = -1;
      if (i == 0) {
        stzcpy(channel_ptr->name, "Main", 9);
        stzcpy(channel_ptr->topic, "Main Teleconference Area", 41);
      }
      else if (i == JAILCHN) {
        stzcpy(channel_ptr->name, "Jail", 9);
        stzcpy(channel_ptr->topic, "Rotten Infested Jail Cell", 41);
        stzcpy(channel_ptr->key, config.sysop_key, 16);
      }
    }
  }
  shocst("DialChat: Installing /B's", version);
  for (i = 0; i < NBOARDS; i++) {
    board_ptr = &boards[i];
    key[0] = 'A' + i;
#ifdef GCWINNT
    if (dfaAcqEQ(NULL, key, 0)) {
      memmove(board_ptr, dfaBB->data + 5, sizeof(struct board_rec));
#else
    if (acqbtv(NULL, key, 0)) {
      movmem(dfaBB->data + 5, board_ptr, sizeof(struct board_rec));
#endif
      if (board_ptr->max == 0) board_ptr->max = 199;
    }
    else if (i == 0) {
      stzcpy(boards[0].name, "Main", 9);
      stzcpy(boards[0].topic, "Anything goes!", 41);
      boards[0].max = 99;
      stzcpy(boards[1].name, "Comments", 9);
      stzcpy(boards[1].topic, "Comments & Suggestions", 41);
      boards[1].max = 99;
      stzcpy(boards[2].name, "Happy", 9);
      stzcpy(boards[2].topic, "Things that make me happy! :)", 41);
      boards[2].max = 99;
      stzcpy(boards[3].name, "Sad", 9);
      stzcpy(boards[3].topic, "Things that make me sad! :(", 41);
      boards[3].max = 99;
    }
  }
  shocst("DialChat: Checking /B pointers", version);
  for (i = 0; i < NBOARDS; i++) {
    key[0] = 'B' + i;
    board_ptr = &boards[i];
#ifdef GCWINNT
    if (dfaAcqLT(NULL, key, 0)) {
#else
    if (altbtv(NULL, key, 0)) {
#endif
      if (dfaBB->data[0] == 'A' + i) board_ptr->last = atoi(dfaBB->data + 1);
      else board_ptr->last = 0;
    }
    else board_ptr->last = 0;
  }
#ifdef GCWINNT
  dfaRstBlk();
#else
  rstbtv();
#endif
  shocst("DialChat: Installing Actions", version);
#ifdef GCWINNT
  dfaSetBlk(dfaAct);
  if (dfaStepLO(NULL)) {
#else
  setbtv(dfaAct);
  if (slobtv(NULL)) {
#endif
    stzcpy(actions, dfaAct->data, ACTSIZ);
    nactions = 1;
#ifdef GCWINNT
    while (dfaStepNX(NULL)) {
#else
    while (snxbtv(NULL)) {
#endif
      stzcpy(&actions[nactions * ACTSIZ], dfaAct->data, ACTSIZ);
      nactions++;
    }
    sort_actions();
  }
  else nactions = 0; /* Number of known chat actions. */
#ifdef GCWINNT
  dfaRstBlk();
#else
  rstbtv();
#endif
  load_phrases();
  rtkick(10, every_2seconds);
}

/* Initialize DialChat status for the incoming host channel. */
#ifdef GCWINNT
static GBOOL logon(void)
#else
static int logon(void)
#endif
{
  if (!(chat_status & STLOOK)) {
    chat_status |= STLOOK;
    for (othusn = 0; othusn < nmods; othusn++) {
      if (sameas(module[othusn]->descrp, "DialSoft HotKeys")) break;
    }
    if (othusn == nmods) chat_status |= STKEYS;
  }
  usrflg[usrnum] = 0;
  for (othusn = 0; othusn < nterms; othusn++) {
    VDA(othusn)->squelch[usrnum / 32] &= ~BIT(usrnum);
    VDA(othusn)->nuke[usrnum / 32] &= ~BIT(usrnum);
    if (VDA(othusn)->chat_request == usrnum) VDA(othusn)->chat_request = -1;
  }
  return 0;
}

/* Dispatch chat lines, slash commands, bulletin reads, and editor input. */
#ifdef GCWINNT
static GBOOL input_line(void)
#else
static int input_line(void)
#endif
{
  int n;
#ifdef GCWINNT
  SHORT i;
#else
  int i;
#endif
  char text[256];
  char *rest;

  textusn = usrnum;
  setmbk(dialmb);
  if (usrptr->substt >= 100 && usrptr->substt < 200) {
#ifdef GCWINNT
    dfaSetBlk(dfaAct);
#else
    setbtv(dfaAct);
#endif
    if (margc > 0 && (sameas("x", margv[0]) || sameas("exit", margv[0]))) {
      clrxrf();
      switch (usrptr->substt) {
      case SUBACT:
        prfmsg(ACTEXT);
        usrptr->substt = 0;
        break;
      default:
        action_prompt();
      }
    }
    else {
      do {
        bgncnc();
        switch (usrptr->substt) {
        case SUBACT:
          action_command();
          break;
        case SUBBLK:
          btuclo(usrnum);
          prfmsg(INTERP);
          action_prompt();
          break;
        case SUBEDIT:
          action_edit();
          break;
        case SUBDEL:
          action_delete();
          break;
        case SUBSURE:
          action_sure();
          break;
        }
      } while (!endcnc());
    }
  }
  else switch (usrptr->substt) {
  case 0:
    if (!(chat_status & STOPEN)) {
      if (!(usrptr->flags & MASTER)) {
        prfmsg(NOTREG);
        outprf(usrnum);
        return 0;
      }
      prfmsg(REGNOW);
    }
    else if ((chat_status & STDEMO) && (usrptr->flags & MASTER)) prfmsg(ISDEMO, config.demo_days);
    vda->level = 0;
    if (haskey(config.sysop_key)) vda->level = 2;
    else {
      if (usrflg[usrnum] & UFZAP) {
        prfmsg(NOZAPD);
        outprf(usrnum);
        return 0;
      }
      if (haskey(config.idiot_key)) {
        prfmsg(BANNED);
        outprf(usrnum);
        return 0;
      }
      if (haskey(config.normal_key)) vda->level = 1;
      else if (!(usrflg[usrnum] & UFIN)) {
        if (chat_status & STLOCK) {
          prfmsg(LCKMSG);
          outprf(usrnum);
          return 0;
        }
        if ((usrflg[usrnum] & UFTIME) && (config.options & OPTTIME)) {
          prfmsg(NMTIME);
          outprf(usrnum);
          return 0;
        }
        if (usrflg[usrnum] & UFLEFT) {
          prfmsg(NOENTER);
          outprf(usrnum);
          return 0;
        }
        prfmsg(LIMACS, config.time_limit / 60);
        usrflg[usrnum] |= UFIN;
        break;
      }
    }
#ifdef GCWINNT
    dfaSetBlk(dfaChat);
    if (vda->level == 0 || !dfaAcqEQ(vda, usaptr->userid, 0)) {
#else
    setbtv(dfaChat);
    if (vda->level == 0 || !acqbtv(vda, usaptr->userid, 0)) {
#endif
      stzcpy(vda->userid, usaptr->userid, UIDSIZ);
      stzcpy(vda->handle, usaptr->userid, UIDSIZ);
      stzcpy(vda->hello, config.hello, 60);
      stzcpy(vda->byebye, config.byebye, 60);
      stzcpy(vda->enter, config.enter, 10);
      stzcpy(vda->prompt, config.prompt, 30);
      vda->flags = config.flags;
      vda->logon_chan = config.logon_chan;
      for (i = 0; i < 8; i++) vda->watch[i] = 0;
      for (i = 0; i < NBOARDS; i++) vda->last_read[i] = 1;
      for (i = 0; i < 20; i++) vda->colors[i] = config.colors[i];
#ifdef GCWINNT
      memset(vda->slot, 0, 4000);
      if (haskey(config.sysop_key) || haskey(config.normal_key)) dfaInsertV(vda, strlen(vda->slot) + 1001);
#else
      setmem(vda->slot, 4000, 0);
      if (haskey(config.sysop_key) || haskey(config.normal_key)) invbtv(vda, strlen(vda->slot) + 1001);
#endif
      if (haskey(config.sysop_key)) prfmsg(WELCUMS);
    }
    vda->line = channel[usrnum];
    btumil(usrnum, 255);
    btuxnf(usrnum, 0, 19);
    if (chat_status & STKEYS) btuchi(usrnum, talk_key);
    btutsw(usrnum, usaptr->scnwid);
    set_handle(usrnum, vda->handle);
    vda->answers[0] = '\0';
    vda->chan = vda->logon_chan;
    vda->last_private = vda->chat_request = vda->chat_with = -1;
    usrflg[usrnum] |= UFIN;
    usrptr->substt = SUBTALK;
    for (i = NPUBLIC; i < NCHANS; i++) vda->watch[i / 32] &= ~BIT(i);
    prfmsg(WELCUM1, handle_for(usrnum, usrnum), count_users());
#ifdef GCWINNT
    if (dfaAcqEQ(NULL, "Logon Message:", 0)) {
      prf("\33[0m");
      prf(USERREC->slot);
      prf("\n\n");
    }
    outprf(usrnum);
    clrprf();
#endif
    list_users(-1);
    prf("\n");
    n = count_new();
    if (n > 0) prfmsg(BBNEWCNT, n);
    outprf(usrnum);
    clrprf();
    if (!INVIS(usrnum)) {
      tell_all(TOLOGON, usrnum, LGN, 1, usrnum, vda->hello, NULL);
      vda->last_time = now();
      vda->last_date = today();
    }
    break;
  case SUBLIST:
    btumil(usrnum, 255);
    if (chat_status & STKEYS) btuchi(usrnum, talk_key);
    usrptr->substt = SUBTALK;
    if (usrflg[usrnum] & UFNOINJ) usrptr->flags &= ~NOINJO;
    prfmsg(INTERP);
    prf("\33[0;37m");
    prf(vda->prompt);
    break;
  case SUBCHAT:
    if (sameas("x", margv[0])) join_channel(vda->logon_chan);
    else if (sameto("/t", margv[0]) && ISNUM(margv[0][2])) join_channel(atoi(margv[0] + 2));
    else if (sameas("/join", margv[0])) join_channel(-1);
    else if (sameas("/line", margv[0])) {
      end_chat(usrnum);
      end_chat(vda->chat_with);
      vda->chan -= 1000;
      VDA(vda->chat_with)->chan -= 1000;
      tell_user(CHATENTL, vda->chat_with, handle_for(vda->chat_with, usrnum), NULL, NULL);
      prfmsg(CHATENTL, handle_for(usrnum, vda->chat_with));
    }
    outprf(usrnum);
    return 1;
  case SUBZAP:
    return 0;
  case SUBTALK:
    if (!(chat_status & STOPEN) && !sameas(margv[0], "/config")) {
      prfmsg(REGNOW);
      break;
    }
    vda->stats.words += margc;
    vda->stats.chars += inplen;
    totals.words += margc;
    totals.chars += inplen;
    if (usrptr->flags & INJOIP) break;
    if (margc == 0) {
      if (usrflg[usrnum] & UFREAD) {
        read_new();
        break;
      }
      if (vda->enter[0] != '\0') {
        stzcpy(input, vda->enter, 11);
        parsin();
      }
      else break;
    }
    usrflg[usrnum] &= ~UFREAD;
    if (usrflg[usrnum] & UFAFK) {
      usrflg[usrnum] &= ~UFAFK;
      usrflg[usrnum] |= UFNOAFK;
      vda->answers[0] = '\0';
      prfmsg(AFKOFF);
    }
    if (vda->lines > config.maxlin[vda->level]) {
      tell_all(TOLOGON, usrnum, LINDOUT, 1, usrnum, NULL, NULL);
      byenow(LINOUT);
      outprf(usrnum);
      return 0;
    }
    if (sameas("?", margv[0]) || sameas("/?", margv[0]) || sameas("help", margv[0])) {
      prfmsg(HLPMNU);
      if (vda->level == 2) prfmsg(SHLPMNU);
      prfmsg(HLPMNUF);
      break;
    }
    if (margc == 1 && (margv[0][0] == '/' || sameas("x", margv[0]))) {
      if (sameas("x", margv[0]) || sameas("/q", margv[0])) {
        if (usrflg[usrnum] & UFJAIL) {
          prfmsg(NJAILD);
          break;
        }
        leave();
#ifdef GCWINNT
        dfaSetBlk(dfaChat);
        if (dfaAcqEQ(NULL, "Logoff Message:", 0)) {
          prf("\33[0m");
          prf(USERREC->slot);
          prf("\n\n");
        }
#endif
        prfmsg(GUUDBYE, vda->seconds / 60);
        outprf(usrnum);
        return 0;
      }
      if (sameas("/s", margv[0])) {
        list_users(-1);
        break;
      }
      if (sameas("/sf", margv[0])) {
        prfmsg(FSCNHDR, ncdate(today()), prntim(4, now()), count_users());
        for (othusn = 0; othusn < nterms; othusn++) {
          if (is_here(othusn) && (!INVIS(othusn) || vda->level == 2)) {
            othuap = uacoff(othusn);
            rest = spr("#%02d ", VDA(othusn)->line);
            if (rest[4] == ' ') rest[4] = '\0';
            if (VDA(othusn)->chan > ALONE - 1)
              prfmsg(FSCNLIN, rest, "chatting", handle_for(usrnum, othusn), VDA(othusn)->pad, othuap->userid);
            else prfmsg(FSCNLIN, rest, channels[VDA(othusn)->chan].name, handle_for(usrnum, othusn),
                        VDA(othusn)->pad, othuap->userid);
          }
        }
        prfmsg(FSCNFTR);
        break;
      }
      if (sameas("/ss", margv[0])) {
        prfmsg(SSCNHDR);
        i = 0;
        for (othusn = 0; othusn < nterms; othusn++) {
          if (is_here(othusn) && usrnum != othusn && (!INVIS(othusn) || vda->level == 2)
              && VDA(othusn)->chan == vda->chan) {
            if (i) prfmsg(SSCNCMA);
            i++;
            prfmsg(SSCNUSR, VDA(othusn)->plain);
          }
        }
        if (i == 0) prfmsg(SSCNFTR, "No one else is");
        else if (i == 1) prfmsg(SSCNFTR, " is");
        else prfmsg(SSCNFTR, " are");
        break;
      }
      if (sameas("/sc", margv[0])) {
        list_users(vda->chan);
        break;
      }
      if (sameas("/st", margv[0])) {
        prfmsg(SHTIME, ncdate(today()), prntim(4, now()), vda->seconds / 60);
        break;
      }
      if (sameas("/h", margv[0])) {
        prfmsg(HDLHLP);
        break;
      }
      if (sameas("/p", margv[0])) {
        prfmsg(PRIHLP);
        break;
      }
      if (sameas("/x", margv[0])) {
        prfmsg(SQCHLP);
        break;
      }
      if (sameas("/n", margv[0])) {
        prfmsg(IGNHLP);
        break;
      }
      if (sameas("/c", margv[0])) {
        prfmsg(CHTHLP);
        break;
      }
      if (sameas("/ver", margv[0])) {
        prfmsg(VERSION, version);
        break;
      }
      if (sameas("/??", margv[0])) {
        prfmsg(AHLPMNU1);
        break;
      }
      if (sameas("/sethelp", margv[0])) {
        prfmsg(SETHLP);
        break;
      }
      if (sameas("/join", margv[0])) {
        prfmsg(JOINHLP);
        break;
      }
      if (sameas("/b?", margv[0])) {
        prfmsg(BBMNU);
        break;
      }
      if (sameas("/channel", margv[0])) {
        prfmsg(CHNHLP);
        break;
      }
      if (sameas("/new", margv[0])) {
        prfmsg(NEWFEA);
        break;
      }
      if (sameas("/mod", margv[0])) {
        prfmsg(CHNCRE);
        break;
      }
      if (sameas("/name", margv[0])) {
        prfmsg(NAMEHLP);
        break;
      }
      if (sameas("/boot", margv[0])) {
        prfmsg(BOOTHLP);
        break;
      }
      if (sameas("/invite", margv[0])) {
        prfmsg(INVHLP);
        break;
      }
      if (sameas("/assign", margv[0])) {
        prfmsg(ASNHLP);
        break;
      }
      if (sameas("/watch", margv[0])) {
        prfmsg(WATHLP);
        break;
      }
      if (sameas("/unwatch", margv[0])) {
        prfmsg(WATHLP);
        break;
      }
      if (sameas("/jff", margv[0])) {
        prfmsg(JFF10, with_commas(totals.spoken), with_commas(totals.words), with_commas(totals.chars), with_commas(totals.privates));
        prfmsg(JFF20, with_commas(vda->stats.spoken), with_commas(vda->stats.words), with_commas(vda->stats.chars),
               with_commas(vda->stats.privates));
        prfmsg(JFF30, with_commas(vda->stats.seconds / 60));
        break;
      }
      if (sameas("/bp", margv[0]) || sameas("/br", margv[0])) {
        prfmsg(POSTHLP);
        break;
      }
      if (sameas("/set", margv[0])) {
        tell_all(TOLOGON, usrnum, TMPLGF, 1, usrnum, NULL, NULL);
        fsdroom(FSDSET10, set_spec, 1);
        sprintf(vdatmp, set_fmt, (vda->flags & SETDBL) ? "ON" : "OFF", '\0', (vda->flags & SETBEEP) ? "ON" : "OFF",
                '\0', (vda->flags & SETCHAT) ? "ON" : "OFF", '\0', (vda->flags & SETECHO) ? "ON" : "OFF", '\0',
                (vda->flags & SETNUM) ? "ON" : "OFF", '\0', (vda->flags & SETCLR) ? "ON" : "OFF", '\0',
                (vda->flags & SETACT) ? "ON" : "OFF", '\0', (vda->flags & SETLON) ? "ON" : "OFF", '\0',
                channels[vda->logon_chan].name, '\0', vda->enter, '\0', vda->prompt, '\0', vda->hello, '\0',
                vda->byebye, '\0');
        fsdapr(vda->answers, 4096, vdatmp);
        fsdbkg(fsdrft());
        vda->editing[0] = 0;
        fsdego(check_set, set_done);
        break;
      }
      if (sameas("/color", margv[0])) {
        tell_all(TOLOGON, usrnum, TMPLGF, 1, usrnum, NULL, NULL);
        fsdroom(FSDCLR10, color_spec, 1);
        sprintf(vdatmp, color_fmt, color_names[vda->colors[0]], '\0', color_names[vda->colors[1]], '\0',
                color_names[vda->colors[2]], '\0', color_names[vda->colors[3]], '\0', color_names[vda->colors[4]],
                '\0', color_names[vda->colors[5]], '\0', color_names[vda->colors[6]], '\0',
                color_names[vda->colors[7]], '\0', color_names[vda->colors[8]], '\0', color_names[vda->colors[9]],
                '\0', color_names[vda->colors[10]], '\0', color_names[vda->colors[11]], '\0',
                color_names[vda->colors[12]], '\0', color_names[vda->colors[13]], '\0',
                color_names[vda->colors[14]], '\0');
        fsdapr(vda->answers, 4096, vdatmp);
        fsdbkg(fsdrft());
        vda->editing[0] = 0;
        fsdego(vfyadn, color_done);
        break;
      }
      if (sameas("/sp", margv[0])) {
        prfmsg(PRVHDR);
        for (i = 0; i < NPREVS; i++) {
          if (previous[i].handle[0])
            prfmsg(PRVLIN, ncdate(previous[i].date), prntim(4, previous[i].time), previous[i].userid,
                   previous[i].handle);
        }
        prfmsg(PRVFTR);
        break;
      }
      if (sameas("/t", margv[0]) || sameas("/list", margv[0])) {
        prfmsg(CHNHDR1);
        for (i = 0; i < NCHANS; i++) {
          channel_ptr = &channels[i];
          if (channel_ptr->name[0]) {
            if (channel_ptr->moderator == -1)
              prfmsg(CHNLIN1, i, (vda->watch[i / 32] & BIT(i)) ? spr("*%s", channel_ptr->name)
                                                              : spr(" %s", channel_ptr->name),
                     channel_ptr->topic, "(none)");
            else prfmsg(CHNLIN1, i, channel_ptr->name, channel_ptr->topic, handle_for(usrnum, channel_ptr->moderator));
          }
        }
        prfmsg(CHNFTR1);
        break;
      }
      if (sameas("/public", margv[0])) {
        if (not_moderator()) break;
#ifdef GCWINNT
        memset(channels[vda->chan].invited, 15, sizeof(channels[0].invited));
#else
        setmem(channels[vda->chan].invited, sizeof(channels[0].invited), 15);
#endif
        prfmsg(CHNPUB);
        break;
      }
      if (sameas("/private", margv[0])) {
        if (not_moderator()) break;
#ifdef GCWINNT
        memset(channels[vda->chan].invited, 0, sizeof(channels[0].invited));
#else
        setmem(channels[vda->chan].invited, sizeof(channels[0].invited), 0);
#endif
        prfmsg(CHNPRI);
        break;
      }
      if (sameas("/b", margv[0])) {
        prfmsg(BBHDR);
        for (i = 0; i < NBOARDS; i++) {
          if (vda->last_read[i] > boards[i].last + 1) vda->last_read[i] = boards[i].last + 1;
          if (find_board(&i, 0))
            prfmsg(BBLIN, i, boards[i].name, boards[i].topic, boards[i].last, boards[i].last + 1 - vda->last_read[i]);
        }
        prfmsg(BBFTR);
        break;
      }
      if (sameas("/bnew", margv[0])) {
        for (i = 0; i < NBOARDS; i++) vda->last_read[i] = boards[i].last + 1;
        prfmsg(BBNEWS);
        break;
      }
      if (sameas("/breset", margv[0])) {
        for (i = 0; i < NBOARDS; i++) vda->last_read[i] = 1;
        prfmsg(BBRESET);
        break;
      }
      if ((sameto("/r", margv[0]) && ISNUM(margv[0][2])) || (margc == 1 && sameas("/r", margv[0]))) {
        if (is_member()) {
          if (sameas("/r", margv[0])) i = vda->msgnum == 0 ? 1 : vda->msgnum;
          else i = atoi(margv[0] + 2);
          read_message(i);
        }
        break;
      }
      if (sameas("/rn", margv[0])) {
        if (is_member()) read_message(vda->last_read[vda->board]);
        break;
      }
      if (sameas("/rl", margv[0])) {
        if (is_member()) read_message(boards[vda->board].last);
        break;
      }
      if (sameas("/rb", margv[0])) {
        if (is_member()) {
          vda->msgnum == 0 ? (vda->msgnum = boards[vda->board].last) : (vda->msgnum -= 2);
          if (vda->msgnum < 1) {
            prfmsg(BBNOMS);
            vda->msgnum = 1;
          }
          else read_message(vda->msgnum);
        }
        break;
      }
      if (sameas("/rg", margv[0])) {
        if (is_member()) read_new();
        break;
      }
      if (sameas("/m", margv[0])) {
        tell_all(TOLOGON, usrnum, TMPLGF, 1, usrnum, NULL, NULL);
        stzcpy(vda->answers, "Message Slot", 51);
        bgnedt(4001, vda->slot, 51, vda->answers, slot_done, vda->slot[0] ? ED_FIXTOP : ED_FIXTOP + ED_CLRTXT);
        break;
      }
      if (vda->level == 2) {
        if (sameas("/sysop", margv[0])) {
          prfmsg(SYSMNU11);
          break;
        }
        if (sameas("/sysop2", margv[0])) {
          prfmsg(SYSMNU2);
          break;
        }
        if (sameas("/msg", margv[0])) {
          prfmsg(ALLHLP);
          break;
        }
        if (sameas("/k", margv[0])) {
          prfmsg(KILHLP);
          break;
        }
        if (sameas("/v", margv[0])) {
          prfmsg(GIVHLP);
          break;
        }
        if (sameas("/g", margv[0])) {
          prfmsg(GIVHLP);
          break;
        }
        if (sameas("/j", margv[0])) {
          prfmsg(JAILHLP);
          break;
        }
        if (sameas("/z", margv[0])) {
          prfmsg(ZAPHLP);
          break;
        }
        if (sameas("/line#", margv[0])) {
          prfmsg(LINEHLP);
          break;
        }
        if (sameas("/deluser", margv[0])) {
          prfmsg(DELUSHLP);
          break;
        }
        if (sameas("/ch", margv[0])) {
          prfmsg(CHDLHLP);
          break;
        }
        if (sameas("/delchan", margv[0])) {
          prfmsg(PCDELHLP);
          break;
        }
        if (sameas("/delbb", margv[0])) {
          prfmsg(BCDELHLP);
          break;
        }
        if (sameas("/action", margv[0])) {
          leave();
          usrptr->substt = SUBACT;
          prfmsg(ACTMENU);
          prfmsg(ACTPRM);
          break;
        }
        if (sameas("/createbb", margv[0])) {
          for (i = 0; i < NBOARDS; i++) {
            if (boards[i].name[0] == '\0') break;
          }
          if (i == NBOARDS) prfmsg(BCERR);
          else {
            tell_all(TOLOGON, usrnum, TMPLGF, 1, usrnum, NULL, NULL);
            fsdroom(FSDBB10, board_spec, 1);
            sprintf(vdatmp, board_fmt, "NAME", '\0', "", '\0', "", '\0', "", '\0', 99, '\0');
            vda->editing[0] = NEWREC;
            fsdapr(vda->answers, 4096, vdatmp);
            fsdbkg(fsdrft());
            fsdego(check_board, board_done);
          }
          break;
        }
        if (sameas("/createchan", margv[0])) {
          for (i = 0; i < JAILCHN; i++) {
            if (channels[i].name[0] == '\0') break;
          }
          if (i == JAILCHN) prfmsg(PCERR);
          else {
            tell_all(TOLOGON, usrnum, TMPLGF, 1, usrnum, NULL, NULL);
            fsdroom(FSDPC10, channel_spec, 1);
            sprintf(vdatmp, channel_fmt, "NAME", '\0', "", '\0', "", '\0');
            vda->editing[0] = NEWREC;
            fsdapr(vda->answers, 4096, vdatmp);
            fsdbkg(fsdrft());
            fsdego(check_channel, channel_done);
          }
          break;
        }
        if (sameas("/lock", margv[0])) {
          chat_status ^= STLOCK;
          if (chat_status & STLOCK) prfmsg(LCKON);
          else prfmsg(LCKOFF);
          break;
        }
        if (sameas("/config", margv[0]) && (usrptr->flags & MASTER)) {
          tell_all(TOLOGON, usrnum, TMPLGF, 1, usrnum, NULL, NULL);
          edit_config();
          break;
        }
        if (sameas("/config2", margv[0]) && (usrptr->flags & MASTER)) {
          tell_all(TOLOGON, usrnum, TMPLGF, 1, usrnum, NULL, NULL);
          fsdroom(CNF20, set_spec, 1);
          sprintf(vdatmp, set_fmt, (config.flags & SETDBL) ? "ON" : "OFF", '\0',
                  (config.flags & SETBEEP) ? "ON" : "OFF", '\0', (config.flags & SETCHAT) ? "ON" : "OFF", '\0',
                  (config.flags & SETECHO) ? "ON" : "OFF", '\0', (config.flags & SETNUM) ? "ON" : "OFF", '\0',
                  (config.flags & SETCLR) ? "ON" : "OFF", '\0', (config.flags & SETACT) ? "ON" : "OFF", '\0',
                  (config.flags & SETLON) ? "ON" : "OFF", '\0', channels[config.logon_chan].name, '\0',
                  config.enter, '\0', config.prompt, '\0', config.hello, '\0', config.byebye, '\0');
          vda->editing[0] = 1;
          fsdapr(vda->answers, 4096, vdatmp);
          fsdbkg(fsdrft());
          fsdego(check_set, set_done);
          break;
        }
        if (sameas("/config3", margv[0]) && (usrptr->flags & MASTER)) {
          tell_all(TOLOGON, usrnum, TMPLGF, 1, usrnum, NULL, NULL);
          fsdroom(CNF30, color_spec, 1);
          sprintf(vdatmp, color_fmt, color_names[config.colors[0]], '\0', color_names[config.colors[1]], '\0',
                  color_names[config.colors[2]], '\0', color_names[config.colors[3]], '\0',
                  color_names[config.colors[4]], '\0', color_names[config.colors[5]], '\0',
                  color_names[config.colors[6]], '\0', color_names[config.colors[7]], '\0',
                  color_names[config.colors[8]], '\0', color_names[config.colors[9]], '\0',
                  color_names[config.colors[10]], '\0', color_names[config.colors[11]], '\0',
                  color_names[config.colors[12]], '\0', color_names[config.colors[13]], '\0',
                  color_names[config.colors[14]], '\0');
          fsdapr(vda->answers, 4096, vdatmp);
          fsdbkg(fsdrft());
          vda->editing[0] = 1;
          fsdego(vfyadn, color_done);
          break;
        }
        if (sameas("/dw", margv[0])) {
          tell_all(TOLOGON, usrnum, TMPLGF, 1, usrnum, NULL, NULL);
          fsdroom(FSDDW10, word_spec, 1);
          sprintf(vdatmp, word_fmt, config.word_key, '\0', config.words[0], '\0', config.words[1], '\0',
                  config.words[2], '\0', config.words[3], '\0', config.words[4], '\0', config.words[5], '\0',
                  config.words[6], '\0', config.words[7], '\0', config.words[8], '\0', config.words[9], '\0');
          fsdapr(vda->answers, 4096, vdatmp);
          fsdbkg(fsdrft());
          fsdego(vfyadn, words_done);
          break;
        }
        if (sameas("/si", margv[0])) {
          prfmsg(SYSINFO, ncdate(today()), prntim(4, now()), version, (chat_status & STLOCK) ? "locked" : "unlocked",
                 count_users(), NCHANS, config.time_limit / 60, (config.options & OPTTIME) ? "enabled" : "disabled");
          break;
        }
        if (sameas("/xltfile", margv[0])) {
          load_phrases();
          break;
        }
#ifdef GCWINNT
        if (sameas("/logonmsg", margv[0])) {
          tell_all(TOLOGON, usrnum, TMPLGF, 1, usrnum, NULL, NULL);
          stzcpy(vda->answers, "Logon Message:", UIDSIZ);
          dfaSetBlk(dfaChat);
          if (dfaAcqEQ(NULL, vda->answers, 0)) stzcpy(vda->text, USERREC->slot, 4001);
          else vda->text[0] = '\0';
          bgnedt(4001, vda->text, UIDSIZ, vda->answers, text_done, vda->text[0] ? ED_FIXTOP : ED_FIXTOP + ED_CLRTXT);
          break;
        }
        if (sameas("/logoffmsg", margv[0])) {
          tell_all(TOLOGON, usrnum, TMPLGF, 1, usrnum, NULL, NULL);
          stzcpy(vda->answers, "Logoff Message:", UIDSIZ);
          dfaSetBlk(dfaChat);
          if (dfaAcqEQ(NULL, vda->answers, 0)) stzcpy(vda->text, USERREC->slot, 4001);
          else vda->text[0] = '\0';
          bgnedt(4001, vda->text, UIDSIZ, vda->answers, text_done, vda->text[0] ? ED_FIXTOP : ED_FIXTOP + ED_CLRTXT);
          break;
        }
#endif
      }
    }
    if (margc > 1 && margv[0][0] == '/') {
      if (sameas("/h", margv[0])) {
        if (is_member()) {
          rstrin();
          plain_text(margv[1], vdatmp);
          n = 0;
          for (i = 0; i < nterms; i++) {
            othuap = uacoff(i);
            if (i != usrnum && othuap->userid[0] && is_here(i)
                && (sameto(vdatmp, VDA(i)->plain) || sameto(vdatmp, othuap->userid))) n++;
          }
          if (n >= 1) prfmsg(HDLNSP);
          else {
            depad(margv[1]);
            if (strlen(margv[1]) == 0) prfmsg(HDLHLP);
            else if (has_special(margv[1]) || color_length(margv[1]) > 200) prfmsg(HNDLBAD);
            else {
              set_handle(usrnum, margv[1]);
              prfmsg(HDLNEW);
            }
          }
        }
        break;
      }
      if (sameas("/s", margv[0])) {
        rstrin();
#ifdef GCWINNT
        dfaSetBlk(dfaChat);
        if (dfaAcqGE(NULL, margv[1], 0) && sameto(margv[1], dfaChat->data))
#else
        setbtv(dfaChat);
        if (agebtv(NULL, margv[1], 0) && sameto(margv[1], dfaChat->data))
#endif
          prfmsg(SHWUSR, USERREC->userid, USERREC->handle, ncdate(USERREC->last_date), prntim(4, USERREC->last_time),
                 USERREC->summary);
        else prfmsg(NOSUSR);
        break;
      }
      if (sameas("/m", margv[0])) {
        rstrin();
#ifdef GCWINNT
        dfaSetBlk(dfaChat);
        if (dfaAcqGE(NULL, margv[1], 0) && sameto(margv[1], dfaChat->data)) {
#else
        setbtv(dfaChat);
        if (agebtv(NULL, margv[1], 0) && sameto(margv[1], dfaChat->data)) {
#endif
          if (USERREC->slot[0]) prfmsg(MSGSLOT, USERREC->handle, USERREC->slot);
          else prfmsg(NMSGSLOT, USERREC->handle);
        }
        else prfmsg(NOSUSR);
        break;
      }
      if (sameas("/b", margv[0])) {
        select_board(-1);
        break;
      }
      if (sameas("/set", margv[0])) {
        set_command();
        break;
      }
      if (sameas("/mod", margv[0])) {
        if (is_member()) {
          if (vda->chan < NCHANS && channels[vda->chan].moderator == usrnum) prfmsg(CHNNMD);
          else if (has_control(margv[1]) || has_special(margv[1])) prfmsg(CHNNER);
          else {
            for (i = 0; i < NCHANS; i++) {
              if (sameas(margv[1], channels[i].name)) {
                prfmsg(CHNEXS);
                break;
              }
            }
            for (i = NPUBLIC; channels[i].name[0] && i < NCHANS; i++);
            if (i == NCHANS) prfmsg(CHNMAX);
            else {
              channel_ptr = &channels[i];
              channels[i].key[0] = '\0';
              stzcpy(channel_ptr->name, margv[1], 9);
              stzcpy(channel_ptr->topic, "(private channel)", 41);
              channel_ptr->moderator = usrnum;
              channel_ptr->invited[usrnum / 32] |= BIT(usrnum);
              tell_all(TOCHAN, usrnum, CHNCRT, 0, -1, channel_ptr->name, NULL);
              move_user(usrnum, i);
              prfmsg(CHNCHG, channel_ptr->name, channel_ptr->topic);
              prfmsg(YURMOD);
#ifdef GCWINNT
              memset(channel_ptr->invited, 0, sizeof(channel_ptr->invited));
#else
              setmem(channel_ptr->invited, sizeof(channel_ptr->invited), 0);
#endif
            }
          }
        }
        break;
      }
      if (sameas("/join", margv[0])) {
        if (usrflg[usrnum] & UFJAIL) prfmsg(NJAILD);
        else join_channel(-1);
        break;
      }
      if (sameas("/topic", margv[0])) {
        if (not_moderator()) break;
        rstrin();
        if (has_control(margv[1]) || has_special(margv[1])) {
          prfmsg(TOPBAD);
          break;
        }
        stzcpy(channels[vda->chan].topic, margv[1], 41);
        tell_all(TOCHAN, usrnum, TOPCHG, 0, -1, margv[1], NULL);
        prfmsg(TOPNEW, margv[1]);
        break;
      }
      if (sameas("/name", margv[0])) {
        if (not_moderator()) break;
        if (has_control(margv[1]) || has_special(margv[1])) {
          prfmsg(NAMEBAD);
          break;
        }
        stzcpy(channels[vda->chan].name, margv[1], 9);
        tell_all(TOCHAN, usrnum, NAMECHG, 0, -1, margv[1], NULL);
        prfmsg(NAMENEW, margv[1]);
        break;
      }
      if (sameas("/boot", margv[0])) {
        if (vda->chan <= JAILCHN) prfmsg(NOCANDO);
        else {
          find_user(margv[1], &othusn, &n);
          if (n <= 0) prfmsg(NOTONL);
          else if (n == 1) {
            if (not_allowed()) break;
            if (channels[vda->chan].moderator == othusn) prfmsg(CANTBT, handle_for(usrnum, othusn));
            else {
              VDA(othusn)->chan = 0;
              channels[vda->chan].invited[othusn / 32] &= ~BIT(othusn);
              tell_user(URBOOT, othusn, channels[vda->chan].name, NULL, NULL);
              tell_user(CHNCHG, othusn, channels[1].name, channels[1].topic, NULL);
              tell_all(TOCHAN, usrnum, BOOTED, 0, -1, VDA(othusn)->handle, NULL);
              prfmsg(UBOOTD, handle_for(usrnum, othusn));
            }
          }
        }
        break;
      }
      if (sameas("/invite", margv[0])) {
        if (vda->chan <= JAILCHN) prfmsg(NOCANDO);
        else {
          find_user(margv[1], &othusn, &n);
          if (n <= 0) prfmsg(NOTONL);
          else if (n == 1) {
            if (not_moderator()) break;
            if (othusn == usrnum) prfmsg(NOSELF);
            else {
              channels[vda->chan].invited[othusn / 32] |= BIT(othusn);
              tell_user(URINVTD, othusn, handle_for(othusn, usrnum), channels[vda->chan].name,
                        channels[vda->chan].name);
              prfmsg(INVITED, handle_for(usrnum, othusn));
            }
          }
        }
        break;
      }
      if (sameas("/assign", margv[0])) {
        if (vda->chan <= JAILCHN) prfmsg(NOCANDO);
        else {
          find_user(margv[1], &othusn, &n);
          if (n <= 0) prfmsg(NOTONL);
          else if (n == 1) {
            if (not_allowed()) break;
            channels[vda->chan].moderator = othusn;
            tell_user(ASNMOD, othusn, handle_for(othusn, usrnum), NULL, NULL);
            tell_all(TOCHAN, usrnum, ASNANC, 0, othusn, VDA(othusn)->handle, NULL);
            prfmsg(ASNDOK, handle_for(usrnum, othusn));
          }
        }
        break;
      }
      if (sameas("/watch", margv[0])) {
        if (is_member()) {
          if (sameas("all", margv[1])) {
            for (i = 0; i < NCHANS; i++) {
              if (channels[i].name[0] && find_channel(&i, 0)) vda->watch[i / 32] |= BIT(i);
              else vda->watch[i / 32] &= ~BIT(i);
            }
            prfmsg(WATALL);
          }
          else {
            if (ISNUM(margv[1][0])) i = atoi(margv[1]);
            else {
              for (i = 0; i < NCHANS; i++) {
                if (sameas(channels[i].name, margv[1])) break;
              }
            }
            if (i >= NCHANS || channels[i].name[0] == '\0') prfmsg(WATNOK);
            else {
              if (!find_channel(&i, 1)) break;
              vda->watch[i / 32] |= BIT(i);
              prfmsg(WATOK, channels[i].name);
            }
          }
        }
        break;
      }
      if (sameas("/unwatch", margv[0])) {
        if (sameas("all", margv[1])) {
          for (i = 0; i < 8; i++) vda->watch[i] = 0;
          prfmsg(WATNON);
          break;
        }
        if (ISNUM(margv[1][0])) i = atoi(margv[1]);
        else {
          for (i = 0; i < NCHANS; i++) {
            if (sameas(channels[i].name, margv[1])) break;
          }
        }
        if (i >= NCHANS || channels[i].name[0] == '\0') {
          prfmsg(WATNOK);
          break;
        }
        vda->watch[i / 32] &= ~BIT(i);
        prfmsg(WATOKN, channels[i].name);
        break;
      }
      if (sameas("/bp", margv[0]) || sameas("/br", margv[0])) {
        if (is_member()) {
          board_ptr = &boards[vda->board];
          if (sameas("/br", margv[0])) {
            if (vda->msgnum == 0) vda->msgnum = board_ptr->last;
            itoa(vda->msgnum + 999, BBREC->reply, 10);
            BBREC->reply[0] = '#';
          }
          else BBREC->reply[0] = '\0';
          carets(margv[1]);
          board_ptr->last++;
          itoa(board_ptr->last + 1000, BBREC->key, 10);
          BBREC->key[0] = 'A' + vda->board;
          stzcpy(BBREC->userid, usaptr->userid, UIDSIZ);
          stzcpy(BBREC->handle, vda->handle, 256);
          stzcpy(BBREC->text, margv[1], 256);
          BBREC->date = today();
          BBREC->time = now();
#ifdef GCWINNT
          dfaSetBlk(dfaBB);
          dfaInsertDup(NULL);
#else
          setbtv(dfaBB);
          dinsbtv(NULL);
#endif
          prfmsg(BBPOSTD, board_ptr->last, vda->board, board_ptr->name);
        }
        break;
      }
      if (vda->level == 2) {
        if (sameas("/delchan", margv[0])) {
          if (ISNUM(margv[1][0])) i = atoi(margv[1]);
          else i = -1;
          if (find_channel(&i, 1)) {
            channel_ptr = &channels[i];
            if (i == 0 || i >= 19) prfmsg(PCDELDN1, channel_ptr->name);
            else if (count_channel(i) == 0) {
              dfaBB->data[0] = 'a' + i;
              dfaBB->data[1] = '\0';
#ifdef GCWINNT
              dfaSetBlk(dfaBB);
              if (dfaAcqEQ(NULL, dfaBB->data, 0)) {
                dfaDelete();
#else
              setbtv(dfaBB);
              if (acqbtv(NULL, dfaBB->data, 0)) {
                delbtv();
#endif
                prfmsg(PCDELD, channel_ptr->name);
#ifdef GCWINNT
                memset(channel_ptr, 0, sizeof(struct channel_rec));
#else
                setmem(channel_ptr, sizeof(struct channel_rec), 0);
#endif
                shocst("DialChat: Channel Deleted", "%s deleted %s", usaptr->userid, channel_ptr->name);
              }
            }
            else prfmsg(PCDELDNO, channel_ptr->name);
          }
          break;
        }
        if (sameas("/delbb", margv[0])) {
          if (ISNUM(margv[1][0])) i = atoi(margv[1]);
          else i = -1;
          if (find_board(&i, 1)) {
            board_ptr = &boards[i];
            if (i == 0) prfmsg(BCDELDNO, board_ptr->name);
            else {
              vda->del_board = i;
              vda->del_msg = 1;
              begin_polling(usrnum, clean_board);
              prfmsg(BCDELING, board_ptr->name);
            }
          }
          break;
        }
        if (sameas("/msg", margv[0])) {
          rstrin();
          rest = skpwht(input + 4);
          depad(rest);
          tell_all(TOALL, usrnum, ALLMSG, 0, -1, rest, NULL);
          break;
        }
        if (sameas("/line#", margv[0])) {
          if (margc < 2) prfmsg(LINEHLP);
          else {
            i = atoi(margv[1]);
            find_user(margv[2], &othusn, &n);
            if (n <= 0) prfmsg(NOTONL);
            else if (n == 1) {
              VDA(othusn)->line = i;
              prfmsg(LINECHG, handle_for(usrnum, othusn), i);
            }
          }
          break;
        }
        if (sameas("/ch", margv[0])) {
          if (margc < 3) prfmsg(CHDLHLP);
          else {
            rest = find_user(margv[1], &othusn, &n);
            if (n <= 0) prfmsg(NOTONL);
            else if (n == 1) {
              othuap = uacoff(othusn);
              shocst("DialChat: User /CH'd", "%s /CH'd %s", usaptr->userid, othuap->userid);
              prfmsg(CHDLNEW, handle_for(usrnum, othusn), rest);
              set_handle(othusn, rest);
            }
          }
          break;
        }
        if (sameas("/deluser", margv[0])) {
          rstrin();
#ifdef GCWINNT
          dfaSetBlk(dfaChat);
          if (dfaAcqGE(NULL, margv[1], 0) && sameto(margv[1], dfaChat->data)) {
#else
          setbtv(dfaChat);
          if (agebtv(NULL, margv[1], 0) && sameto(margv[1], dfaChat->data)) {
#endif
            prfmsg(UDELED, dfaChat->data);
#ifdef GCWINNT
            dfaDelete();
#else
            delbtv();
#endif
          }
          else prfmsg(NOSUSR);
          break;
        }
      }
    }
    if (margc >= 1 && margv[0][0] == '/') {
      if (sameas("/p", margv[0]) || (sameto("/p", margv[0]) && (ISNUM(margv[0][2]) || margv[0][2] == '-'))) {
        carets(input);
        rest = find_user(margv[0] + 2, &othusn, &n);
        if (n == 1 || n == -1) send_private(othusn, rest);
        else if (n == 0) prfmsg(NOTONL);
        break;
      }
      if (sameto("//", margv[0])) {
        carets(input);
        if (vda->last_private == -1) prfmsg(NOTONL);
        else if (input[2] == ' ') send_private(vda->last_private, input + 3);
        else send_private(vda->last_private, input + 2);
        break;
      }
      if (sameas("/c", margv[0]) || (sameto("/c", margv[0]) && ISNUM(margv[0][2]))) {
        if (is_member()) {
          if (margc == 1) find_user(margv[0] + 2, &othusn, &n);
          else find_user(margv[1], &othusn, &n);
          if (usrflg[usrnum] & UFJAIL) prfmsg(NJAILD);
          else if (n == 1) {
            if (usrnum == othusn) {
              tell_all(TOCHAN, usrnum, CHNLEFT, 0, -1, NULL, NULL);
              move_user(usrnum, usrnum + ALONE);
              vda->chat_with = -1;
              prfmsg(CHATENTS);
            }
            else if (VDA(othusn)->chat_request == usrnum) {
              tell_all(TOCHAN, usrnum, CHTTNG, 0, othusn, VDA(othusn)->handle, NULL);
              move_user(usrnum, usrnum + INCHAT);
              move_user(othusn, usrnum + INCHAT);
              start_chat(usrnum);
              start_chat(othusn);
              vda->chat_with = othusn;
              VDA(othusn)->chat_with = usrnum;
              vda->chat_request = VDA(othusn)->chat_request = -1;
              tell_user(CHATENT, othusn, handle_for(othusn, usrnum), NULL, NULL);
              prfmsg(CHATENT, handle_for(usrnum, othusn));
            }
            else if (VDA(othusn)->flags & SETCHAT) {
              vda->chat_request = othusn;
              tell_user(CHTREQ, othusn, handle_for(othusn, usrnum), vda->plain, NULL);
              prfmsg(CHTOK, handle_for(usrnum, othusn));
            }
            else prfmsg(CHTNOK, handle_for(usrnum, othusn));
          }
          else if (n <= 0) prfmsg(NOTONL);
        }
        break;
      }
      if (sameas("/x", margv[0]) || (sameto("/x", margv[0]) && ISNUM(margv[0][2]))) {
        if (margc == 1) find_user(margv[0] + 2, &othusn, &n);
        else find_user(margv[1], &othusn, &n);
        if (n <= 0) prfmsg(NOTONL);
        else if (n == 1) {
          if (vda->squelch[othusn / 32] ^= BIT(othusn)) prfmsg(SQCON, handle_for(usrnum, othusn));
          else prfmsg(SQCOFF, handle_for(usrnum, othusn));
        }
        break;
      }
      if (sameas("/n", margv[0]) || (sameto("/n", margv[0]) && ISNUM(margv[0][2]))) {
        if (margc == 1) find_user(margv[0] + 2, &othusn, &n);
        else find_user(margv[1], &othusn, &n);
        if (n <= 0) prfmsg(NOTONL);
        else if (n == 1) {
          if (vda->nuke[othusn / 32] ^= BIT(othusn)) prfmsg(IGNON, handle_for(usrnum, othusn));
          else prfmsg(IGNOFF, handle_for(usrnum, othusn));
        }
        break;
      }
      if (sameto("/t", margv[0]) && ISNUM(margv[0][2])) {
        if (usrflg[usrnum] & UFJAIL) prfmsg(NJAILD);
        else join_channel(atoi(margv[0] + 2));
        break;
      }
      if (sameto("/b", margv[0]) && ISNUM(margv[0][2])) {
        select_board(atoi(margv[0] + 2));
        break;
      }
      if (sameas("/afk", margv[0])) {
        usrflg[usrnum] |= UFAFK;
        if (!(usrflg[usrnum] & UFNOAFK)) tell_all(TOCHAN, usrnum, GONAFK, 0, -1, NULL, NULL);
        if (margc == 1) prfmsg(AFKON);
        else {
          carets(margv[1]);
          stzcpy(vda->answers, margv[1], 250);
          prfmsg(AFKONM, vda->answers);
        }
        break;
      }
      if (sameas("/aut", margv[0])) {
        if (is_member()) {
          if (margc == 1) {
            vda->summary[0] = '\0';
            prfmsg(SUMNSET);
          }
          else {
            carets(margv[1]);
            stzcpy(vda->summary, margv[1], 256);
            prfmsg(SUMSET);
          }
          save_user();
        }
        break;
      }
      if (sameas("/sm", margv[0])) {
        if (margc > 1) {
          rstrin();
          nxtcmd = margv[1];
          stzcpy(text, cncuid(), UIDSIZ);
        }
        else text[0] = '\0';
#ifdef GCWINNT
        dfaSetBlk(dfaChat);
        if (dfaQueryGE(text, 0)) {
#else
        setbtv(dfaChat);
        if (qgebtv(text, 0)) {
#endif
          btumil(usrnum, 255);
          vda->list_pos = 0;
          usrptr->substt = SUBLIST;
          if (usrptr->flags & NOINJO) usrflg[usrnum] |= UFNOINJ;
          btuinj(usrnum, CYCLE);
        }
        break;
      }
      if ((sameto("/sc", margv[0]) && ISNUM(margv[0][3])) || sameas("/sc", margv[0])) {
        if (margc > 1) {
          for (i = 0; i < NCHANS; i++) {
            if (sameto(margv[1], channels[i].name)) break;
          }
          if (i == NCHANS) prfmsg(CHNERR);
          else list_users(i);
          break;
        }
        i = atoi(margv[0] + 3);
        if (i >= 0 && i < NCHANS) {
          if (channels[i].name[0] == '\0') prfmsg(CHNERR);
          else list_users(i);
        }
        else prfmsg(CHNERR);
        break;
      }
      if ((sameto("/bd", margv[0]) && ISNUM(margv[0][3])) || (margc == 1 && sameas("/bd", margv[0]))) {
        if (is_member()) {
          if (sameas("/bd", margv[0])) {
            if (vda->msgnum == 0) {
              prfmsg(BDHELP);
              break;
            }
            else delete_message(vda->msgnum - 1);
          }
          else delete_message(atoi(margv[0] + 3));
        }
        break;
      }
      if (vda->level == 2) {
        if (sameas("/z", margv[0]) || (sameto("/z", margv[0]) && ISNUM(margv[0][2]))) {
          if (margc == 1) find_user(margv[0] + 2, &othusn, &n);
          else find_user(margv[1], &othusn, &n);
          if (n <= 0) prfmsg(NOTONL);
          else if (n == 1 && usrnum != othusn) {
            usrflg[othusn] |= UFZAP;
            usrflg[othusn] &= ~UFJAIL;
            tell_user(URZAPD, othusn, handle_for(othusn, usrnum), NULL, NULL);
            prfmsg(UZAPD, handle_for(usrnum, othusn));
            i = usrnum;
            curusr(othusn);
            usrptr->substt = SUBZAP;
            leave();
            curusr(i);
          }
          break;
        }
        if (sameas("/k", margv[0]) || (sameto("/k", margv[0]) && ISNUM(margv[0][2]))) {
          if (margc == 1) find_user(margv[0] + 2, &othusn, &n);
          else find_user(margv[1], &othusn, &n);
          if (n <= 0) prfmsg(NOTONL);
          else if (n == 1) {
            i = usrnum;
            othuap = uacoff(othusn);
            shocst("DialChat: User /K'd", "%s /K'd %s", usaptr->userid, othuap->userid);
            usrflg[othusn] |= UFKILL;
            curusr(othusn);
            byenow(KILMSG);
            curusr(i);
            prfmsg(UKILLD, handle_for(usrnum, othusn));
          }
          break;
        }
        if ((usrptr->flags & MASTER) && (sameas("/g", margv[0]) || (sameto("/g", margv[0]) && ISNUM(margv[0][2])))) {
          if (margc <= 2) rest = find_user(margv[0] + 2, &othusn, &n);
          else rest = find_user(margv[1], &othusn, &n);
          if (n <= 0) prfmsg(NOTONL);
          else if (n == 1) {
            othuap = uacoff(othusn);
            shocst("DialChat: User /G'd", "%s /G'd %s", usaptr->userid, othuap->userid);
            if (rest[0] == config.left[0]) {
              VDA(othusn)->level = 0;
              tell_user(URDEMD, othusn, handle_for(othusn, usrnum), NULL, NULL);
              prfmsg(UDEMD, handle_for(usrnum, othusn));
            }
            else if (rest[0] == config.left[1]) {
              VDA(othusn)->level = 1;
              tell_user(URVALD, othusn, handle_for(othusn, usrnum), NULL, NULL);
              prfmsg(UVALD, handle_for(usrnum, othusn));
            }
            else if (rest[0] == config.left[2]) {
              VDA(othusn)->level = 2;
              tell_user(URSYSD, othusn, handle_for(othusn, usrnum), NULL, NULL);
              prfmsg(USYSD, handle_for(usrnum, othusn));
            }
            else prfmsg(GIVHLP);
          }
          break;
        }
        if (sameas("/v", margv[0]) || (sameto("/v", margv[0]) && ISNUM(margv[0][2]))) {
          if (margc == 1) find_user(margv[0] + 2, &othusn, &n);
          else find_user(margv[1], &othusn, &n);
          if (n <= 0) prfmsg(NOTONL);
          else if (n == 1) {
            VDA(othusn)->level = 1;
            tell_user(URVALD, othusn, handle_for(othusn, usrnum), NULL, NULL);
            prfmsg(UVALD, handle_for(usrnum, othusn));
          }
          break;
        }
        if (sameas("/j", margv[0]) || (sameto("/j", margv[0]) && ISNUM(margv[0][2]))) {
          if (margc == 1) find_user(margv[0] + 2, &othusn, &n);
          else find_user(margv[1], &othusn, &n);
          if (n <= 0) prfmsg(NOTONL);
          else if (n == 1) {
            usrflg[othusn] ^= UFJAIL;
            if (usrflg[othusn] & UFJAIL) {
              move_user(othusn, JAILCHN);
              tell_user(URJAILD, othusn, handle_for(othusn, usrnum), NULL, NULL);
              tell_user(CHNCHG, othusn, channels[JAILCHN].name, channels[JAILCHN].topic, NULL);
              tell_all(TOCHAN, usrnum, JAILD, 0, -1, VDA(othusn)->handle, NULL);
              prfmsg(UJAILD, handle_for(usrnum, othusn));
            }
            else {
              usrflg[othusn] &= ~UFJAIL;
              tell_user(URFREE, othusn, handle_for(othusn, usrnum), NULL, NULL);
              prfmsg(UFREED, handle_for(usrnum, othusn));
            }
          }
          break;
        }
        if (sameas("/editbb", margv[0])) {
          if (margc == 1) i = vda->board;
          else {
            if (ISNUM(margv[1][0])) i = atoi(margv[1]);
            else i = -1;
            if (!find_board(&i, 1)) break;
          }
          vda->editing[0] = i;
          board_ptr = &boards[i];
          tell_all(TOLOGON, usrnum, TMPLGF, 1, usrnum, NULL, NULL);
          fsdroom(FSDBB10, board_spec, 1);
          sprintf(vdatmp, board_fmt, board_ptr->name, '\0', board_ptr->topic, '\0', board_ptr->key, '\0',
                  board_ptr->moderator, '\0', board_ptr->max, '\0');
          fsdapr(vda->answers, 4096, vdatmp);
          fsdbkg(fsdrft());
          fsdego(check_board, board_done);
          break;
        }
        if (sameas("/editchan", margv[0])) {
          if (margc == 1) i = vda->chan;
          else {
            if (ISNUM(margv[1][0])) i = atoi(margv[1]);
            else i = -1;
            if (!find_channel(&i, 1)) break;
          }
          if (i > JAILCHN) {
            prfmsg(NOCANDO);
            break;
          }
          vda->editing[0] = i;
          channel_ptr = &channels[i];
          tell_all(TOLOGON, usrnum, TMPLGF, 1, usrnum, NULL, NULL);
          fsdroom(FSDPC10, channel_spec, 1);
          sprintf(vdatmp, channel_fmt, channel_ptr->name, '\0', channel_ptr->topic, '\0', channel_ptr->key, '\0');
          fsdapr(vda->answers, 4096, vdatmp);
          fsdbkg(fsdrft());
          fsdego(check_channel, channel_done);
          break;
        }
      }
    }
    if (sameas("action", margv[0])) {
      if (margc > 1 && sameas("list", margv[1])) {
        list_actions();
        break;
      }
      prfmsg(ACTHLP);
      break;
    }
    if (margc == 1 && sameas("actions", margv[0])) {
      list_actions();
      break;
    }
    if ((usrptr->flags & INVISB) && !(usrptr->flags & MASTER)) {
      prfmsg(INVTLK);
      break;
    }
#ifdef GCWINNT
    if (isalpha((UCHAR)margv[0][0]) && vda->level && (vda->flags & SETACT)) {
#else
    if (isalpha((unsigned char)margv[0][0]) && vda->level && (vda->flags & SETACT)) {
#endif
      if (sameas("ga", margv[0]) && haskey(config.action_key)) {
        if (margc > 1) {
          vda->lines += 2;
          rstrin();
          if (strlen(margv[1]) > 90) margv[1][90] = '\0';
          rest = spr("%s %s", vda->plain, margv[1]);
          tell_all(TOACT, usrnum, ACTLIN, 0, -1, rest, NULL);
          tell_user(ACTLIN, usrnum, rest, NULL, NULL);
        }
        else prfmsg(NEEDRESP);
        break;
      }
      for (i = 0; i < nactions && (margv[0][0] | ' ') > actions[i * ACTSIZ]; i++);
      while (i < nactions && (margv[0][0] | ' ') == actions[i * ACTSIZ] && !sameas(margv[0], &actions[i * ACTSIZ])) i++;
      if (i < nactions && sameas(margv[0], &actions[i * ACTSIZ])) {
#ifdef GCWINNT
        dfaSetBlk(dfaAct);
        dfaAcqEQ(NULL, &actions[i * ACTSIZ], 0);
#else
        setbtv(dfaAct);
        acqbtv(NULL, &actions[i * ACTSIZ], 0);
#endif
        if (haskey(ACTREC->key)) {
          vda->lines += 2;
          if (margc > 1) {
            rstrin();
            find_user(margv[1], &othusn, &n);
            if (n == 1) {
              action_text(text, ACTREC->target, 1);
              if (sameto(margv[margc - 1], "private")) {
                tell_all(TOACT1, usrnum, ACTLINP, 0, othusn, text, NULL);
                action_text(text, ACTREC->response, 0);
                prfmsg(ACTLINPP, text);
                break;
              }
              tell_all(TOACT1, usrnum, ACTLIN, 0, othusn, text, NULL);
              action_text(text, ACTREC->target, 0);
              tell_all(TOACT, usrnum, ACTLIN, 0, othusn, text, NULL);
              action_text(text, ACTREC->response, 0);
              prfmsg(ACTLIN, text);
              break;
            }
          }
          else {
            action_text(text, ACTREC->all_target, 0);
            tell_all(TOACT, usrnum, ACTLIN, 0, usrnum, text, NULL);
            action_text(text, ACTREC->all_response, 0);
            prfmsg(ACTLIN, text);
            break;
          }
        }
      }
    }
    carets(input);
    if (margv[0][0] == '/') {
      rest = find_user(margv[0] + 1, &othusn, &n);
      if (n == 1 || n == -1) send_private(othusn, rest);
      else if (n == 0) prfmsg(NOCMND);
      break;
    }
    if (input[0] == '_') input[0] = ' ';
    if (vda->chan > ALONE - 1) {
      tell_all(TOTALK1, usrnum, CHTTLK, 0, vda->chat_with, input, NULL);
      if (vda->chat_with != usrnum) tell_all(TOTALK1, usrnum, CHTTLK, 0, usrnum, input, NULL);
      break;
    }
    vda->lines++;
    vda->stats.spoken += margc;
    totals.spoken += margc;
    plain_text(input, vdatmp);
    if (!haskey(config.word_key)) {
      for (i = 0; i < NWORDS; i++) {
        if (config.words[i][0] && samein(config.words[i], vdatmp)) {
          usrflg[usrnum] |= UFDEATH;
          byenow(DWMSG);
          break;
        }
      }
      if (i != NWORDS) break;
    }
    if (margv[0][0] == '>') {
      if (margc == 1 || input[1] == ' ') prfmsg(DIRHLP);
      else if (sameto(">all", margv[0]) && margv[0][4] == ' ') tell_all(TOTALK, usrnum, DIRTLK, 1, -1, "you", margv[1]);
      else {
        rest = find_user(margv[0] + 1, &othusn, &n);
        if (n == 1) {
          tell_all(TOTALK, usrnum, DIRTLK, 1, othusn, VDA(othusn)->plain, rest);
          tell_all(TOTALK1, usrnum, DIRTLK, 1, othusn, "you", rest);
        }
        else tell_all(TOTALK, usrnum, DIRTLK, 1, -1, "?", rest + 1);
      }
      break;
    }
    tell_all(TOTALK, usrnum, TLK, 1, -1, input, NULL);
    break;
  }
  if (usrptr->substt == SUBTALK) {
    prf("\33[0;37m");
    prf(vda->prompt);
  }
  outprf(usrnum);
  return 1;
}

/* Handle host status events while the user is in DialChat. */
static void status_input(void)
{
  if (usrptr->state == dialstt && usrptr->substt == SUBLIST) {
    if (btuoba(usrnum) < outbsz - 512) {
      btuinj(usrnum, CYCLE);
      return;
    }
    setmbk(dialmb);
#ifdef GCWINNT
    dfaSetBlk(dfaChat);
#else
    setbtv(dfaChat);
#endif
    if (vda->list_pos == 0) {
      prfmsg(MEMHDR1);
#ifdef GCWINNT
      dfaAbsRec(NULL, 0);
#else
      gcrbtv(NULL, 0);
#endif
    }
#ifdef GCWINNT
    else dfaGetAbs(NULL, vda->list_pos, 0);
    memset(scratch, 0, 255);
    memset(scratch, ' ', 29 - (strlen(USERREC->handle) - color_length(USERREC->handle)));
#else
    else gabbtv(NULL, vda->list_pos, 0);
    setmem(scratch, 255, 0);
    setmem(scratch, 29 - (strlen(USERREC->handle) - color_length(USERREC->handle)), ' ');
#endif
    prfmsg(MEMLIN1, USERREC->userid, USERREC->handle, scratch, USERREC->slot[0] ? "\33[1mYes" : "No ");
#ifdef GCWINNT
    if (dfaQueryNX()) {
      vda->list_pos = dfaAbs();
#else
    if (qnxbtv()) {
      vda->list_pos = absbtv();
#endif
      btuinj(usrnum, CYCLE);
    }
    else {
      prfmsg(MEMFTR1);
      usrptr->substt = SUBTALK;
      if (usrflg[usrnum] & UFNOINJ) usrptr->flags &= ~NOINJO;
      prf("\33[0;37m");
      prf(vda->prompt);
      if (chat_status & STKEYS) btuchi(usrnum, talk_key);
    }
    outprf(usrnum);
  }
  else dfsthn();
}

/* End the DialChat session when the carrier drops. */
static void hangup(void)
{
  setmbk(dialmb);
  if (is_here(usrnum)) leave();
}

/* Remove the deleted user's saved DialChat record. */
static void delete_account(char *userid)
{
#ifdef GCWINNT
  dfaSetBlk(dfaChat);
  if (dfaAcqEQ(NULL, userid, 0)) dfaDelete();
#else
  setbtv(dfaChat);
  if (acqbtv(NULL, userid, 0)) delbtv();
#endif
}

/* Close DialChat's files during host shutdown. */
static void shutdown(void)
{
  int i, j;

  setmbk(dialmb);
#ifdef GCWINNT
  dfaSetBlk(dfaBB);
#else
  setbtv(dfaBB);
#endif
  shocst("DialChat: Saving channels", version);
  for (i = 0; i <= JAILCHN; i++) {
    channel_ptr = &channels[i];
    if (channel_ptr->name[0]) {
      dfaBB->data[0] = 'a' + i;
      dfaBB->data[1] = '\0';
#ifdef GCWINNT
      textusn = dfaAcqEQ(NULL, dfaBB->data, 0);
      memmove(dfaBB->data + 5, channel_ptr, sizeof(struct channel_rec));
      if (textusn) dfaUpdateDup(NULL);
      else dfaInsertDup(NULL);
#else
      textusn = acqbtv(NULL, dfaBB->data, 0);
      movmem(channel_ptr, dfaBB->data + 5, sizeof(struct channel_rec));
      if (textusn) dupdbtv(NULL);
      else dinsbtv(NULL);
#endif
    }
  }
  shocst("DialChat: Cleaning Bulletins", version);
  for (i = 0; i < NBOARDS; i++) {
    board_ptr = &boards[i];
    if (board_ptr->name[0]) {
      dfaBB->data[0] = 'A' + i;
      dfaBB->data[1] = '\0';
#ifdef GCWINNT
      textusn = dfaAcqEQ(NULL, dfaBB->data, 0);
      memmove(dfaBB->data + 5, board_ptr, sizeof(struct board_rec));
      if (textusn) dfaUpdateDup(NULL);
      else dfaInsertDup(NULL);
#else
      textusn = acqbtv(NULL, dfaBB->data, 0);
      movmem(board_ptr, dfaBB->data + 5, sizeof(struct board_rec));
      if (textusn) dupdbtv(NULL);
      else dinsbtv(NULL);
#endif
      if (board_ptr->last > board_ptr->max) {
        for (j = 0; j <= board_ptr->last; j++) {
          itoa(j + 1000, dfaBB->data, 10);
          dfaBB->data[0] = 'A' + i;
#ifdef GCWINNT
          if (dfaAcqEQ(NULL, dfaBB->data, 0) > 0) dfaDelete();
#else
          if (acqbtv(NULL, dfaBB->data, 0) > 0) delbtv();
#endif
        }
      }
    }
  }
  shocst("DialChat: Done with cleanup.", version);
  clsmsg(dialmb);
#ifdef GCWINNT
  dfaClose(dfaChat);
  dfaClose(dfaBB);
  dfaClose(dfaAct);
#else
  clsbtv(dfaChat);
  clsbtv(dfaBB);
  clsbtv(dfaAct);
#endif
}

/* Recognize DialChat's commands from elsewhere in the host. */
static int global_command(void)
{
  if (margc == 0) return 0;
  setmbk(dialmb);
  if (sameas(margv[0], config.scan_cmd)) {
    prfmsg(GSCNHDR, ncdate(today()), prntim(4, now()), count_users());
    for (othusn = 0; othusn < nterms; othusn++) {
      if (is_here(othusn) && (!INVIS(othusn) || haskey(config.sysop_key))) {
        othuap = uacoff(othusn);
        if (VDA(othusn)->chan > ALONE - 1)
          prfmsg(GSCNLIN, VDA(othusn)->line, "chatting", VDA(othusn)->plain, VDA(othusn)->pad, othuap->userid);
        else prfmsg(GSCNLIN, VDA(othusn)->line, channels[VDA(othusn)->chan].name, VDA(othusn)->plain, VDA(othusn)->pad,
                 othuap->userid);
      }
    }
    prfmsg(GSCNFTR);
    outprf(usrnum);
    return 1;
  }
  if (sameas(margv[0], config.chix_cmd)) {
    list_sex(1);
    outprf(usrnum);
    return 1;
  }
  if (sameas(margv[0], config.guys_cmd)) {
    list_sex(0);
    outprf(usrnum);
    return 1;
  }
  return 0;
}

/* Display the online-user list selected by the configured gender command. */
static void list_sex(int girls)
{
  if (girls) prfmsg(CHXHDR);
  else prfmsg(GUYHDR);
  for (othusn = 0; othusn < nterms; othusn++) {
    othuap = uacoff(othusn);
#ifdef GCWINNT
    othusp = usroff(othusn);
#else
    othusp = &user[othusn];
#endif
    if (girls && othuap->sex == 'F' && !INVIS(othusn))
      prfmsg(CHXLST, channel[othusn], othuap->userid, othuap->age, module[othusp->state]->descrp);
    else if (!girls && othuap->sex == 'M' && !INVIS(othusn))
      prfmsg(CHXLST, channel[othusn], othuap->userid, othuap->age, module[othusp->state]->descrp);
  }
  if (girls) prfmsg(CHXFTR);
  else prfmsg(GUYFTR);
}

/* Advance timers, reset input counters, and check for expired sessions. */
static void every_2seconds(void)
{
#ifdef GCWINNT
  int i, n;

  n = usrnum;
#endif
  setmbk(dialmb);
#ifdef GCWINNT
  for (i = 0; i < nterms; i++) {
    curusr(i);
    if (usrptr->usrcls == ACTUSR && is_here(i)) {
#else
  for (usrnum = 0; usrnum < nterms; usrnum++) {
    curusr(usrnum);
    if (usrptr->class == ACTUSR && is_here(usrnum)) {
#endif
      if (vda->level == 0 && vda->seconds > config.time_limit && (config.options & OPTTIME)) {
#ifdef GCWINNT
        usrflg[i] |= UFTIME;
#else
        usrflg[usrnum] |= UFTIME;
#endif
        leave();
        prfmsg(NOTIME);
#ifdef GCWINNT
        outprf(i);
#else
        outprf(usrnum);
#endif
        usrptr->substt = SUBZAP;
      }
      else {
#ifdef GCWINNT
        if (ticks == 15) usrflg[i] &= ~UFNOAFK;
#else
        if (ticks == 15) usrflg[usrnum] &= ~UFNOAFK;
#endif
        vda->lines = 0;
        vda->seconds += 2;
#ifdef GCWINNT
        VDA(i)->stats.seconds += 2;
#else
        VDA(usrnum)->stats.seconds += 2;
#endif
      }
    }
    else {
#ifdef GCWINNT
      if (ticks % 5 == 0) usrflg[i] &= ~UFLEFT;
      if (ticks == 15) usrflg[i] &= ~UFZAP;
#else
      if (ticks % 5 == 0) usrflg[usrnum] &= ~UFLEFT;
      if (ticks == 15) usrflg[usrnum] &= ~UFZAP;
#endif
    }
  }
  ticks = ticks % 15 + 1;
#ifdef GCWINNT
  curusr(n);
#endif
  rtkick(2, every_2seconds);
}

/* Return the ANSI color for the current user's handle. */
static char *hdl_color(void)
{
  return VDA(textusn)->colors[0] <= WHITE ? ansi[VDA(textusn)->colors[0]] : ansi[config.colors[0]];
}

/* Return the configured color for a public chat header. */
static char *talk_hdr(void)
{
  return VDA(textusn)->colors[1] <= WHITE ? ansi[VDA(textusn)->colors[1]] : ansi[config.colors[1]];
}

/* Return the configured color for public chat text. */
static char *talk_msg(void)
{
  return VDA(textusn)->colors[2] <= WHITE ? ansi[VDA(textusn)->colors[2]] : ansi[config.colors[2]];
}

/* Return the configured color for a private message header. */
static char *private_hdr(void)
{
  return VDA(textusn)->colors[3] <= WHITE ? ansi[VDA(textusn)->colors[3]] : ansi[config.colors[3]];
}

/* Return the configured color for private message text. */
static char *private_msg(void)
{
  return VDA(textusn)->colors[4] <= WHITE ? ansi[VDA(textusn)->colors[4]] : ansi[config.colors[4]];
}

/* Return the configured color for a system notice header. */
static char *system_hdr(void)
{
  return VDA(textusn)->colors[5] <= WHITE ? ansi[VDA(textusn)->colors[5]] : ansi[config.colors[5]];
}

/* Return the configured color for system notice text. */
static char *system_msg(void)
{
  return VDA(textusn)->colors[6] <= WHITE ? ansi[VDA(textusn)->colors[6]] : ansi[config.colors[6]];
}

/* Return the configured color for a bulletin header. */
static char *board_hdr(void)
{
  return VDA(textusn)->colors[7] <= WHITE ? ansi[VDA(textusn)->colors[7]] : ansi[config.colors[7]];
}

/* Return the configured color for bulletin text. */
static char *board_msg(void)
{
  return VDA(textusn)->colors[8] <= WHITE ? ansi[VDA(textusn)->colors[8]] : ansi[config.colors[8]];
}

/* Return the configured color for a watched-channel header. */
static char *watch_hdr(void)
{
  return VDA(textusn)->colors[9] <= WHITE ? ansi[VDA(textusn)->colors[9]] : ansi[config.colors[9]];
}

/* Return the configured color for watched-channel chat text. */
static char *watch_msg(void)
{
  return VDA(textusn)->colors[10] <= WHITE ? ansi[VDA(textusn)->colors[10]] : ansi[config.colors[10]];
}

/* Return the configured color for an action header. */
static char *action_hdr(void)
{
  return VDA(textusn)->colors[11] <= WHITE ? ansi[VDA(textusn)->colors[11]] : ansi[config.colors[11]];
}

/* Return the configured color for action text. */
static char *action_msg(void)
{
  return VDA(textusn)->colors[12] <= WHITE ? ansi[VDA(textusn)->colors[12]] : ansi[config.colors[12]];
}

/* Return the configured command for listing online women. */
static char *chix_command(void)
{
  return config.chix_cmd;
}

/* Return the configured command for listing online men. */
static char *guys_command(void)
{
  return config.guys_cmd;
}

/* Return the configured global command for listing users. */
char *scan_command(void)
{
  return config.scan_cmd;
}

/* Process a keystroke for the teleconference input line. */
static char talk_key(int unum, int c)
{
  register int i;

  if (usrflg[unum] & UFCOLOR) chious(unum, "\33[K");
  switch (c) {
  case 8:
    if (VDA(unum)->ncolors
        && (VDA(unum)->color_pos[VDA(unum)->ncolors] == btuibw(unum) || btuibw(unum) == 8)) {
      VDA(unum)->ncolors--;
      i = 0;
      do {
        chiinp(unum, 8);
        i++;
      } while (i < 7);
    }
    return c;
  case 9:
    if (VDA(unum)->ncolors > 20) return 0;
    VDA(unum)->color = VDA(unum)->color % 15 + 1;
    chious(unum, "\33[s");
    chious(unum, picked[VDA(unum)->color]);
    chious(unum, "\33[u");
    usrflg[unum] |= UFCOLOR;
    return 0;
  case '`':
    if (VDA(unum)->ncolors > 20) return 0;
    if (VDA(unum)->color > 1) VDA(unum)->color--;
    else VDA(unum)->color = 15;
    chious(unum, "\33[s");
    chious(unum, picked[VDA(unum)->color]);
    chious(unum, "\33[u");
    usrflg[unum] |= UFCOLOR;
    return 0;
  case 18:
    if (btuibw(unum) && btuinp(unum, scratch) == -1) {
      chious(unum, "\r\n");
      chious(unum, scratch);
    }
    return 0;
  case 27:
    if (btuibw(unum) == 0) return 0;
    btucli(unum);
    chious(unum, "\r\n");
    chious(unum, aborted);
    chious(unum, "\33[0;37m\r\n\r\n");
  case 13:
    usrflg[unum] &= ~UFCOLOR;
    VDA(unum)->color_pos[0] = VDA(unum)->ncolors;
    VDA(unum)->spare2 = VDA(unum)->ncolors = VDA(unum)->color = 0;
    if (btuibw(unum) || c == 13) return c;
    return 0;
  }
  if (c < ' ' || c > '~') return 0;
  if (usrflg[unum] & UFCOLOR) {
    usrflg[unum] &= ~UFCOLOR;
    i = 0;
    do {
      chiinp(unum, picked[VDA(unum)->color][i]);
      i++;
    } while (i < 7);
    VDA(unum)->color_pos[++VDA(unum)->ncolors] = btuibw(unum);
  }
  if (c == ' ' && btuibw(unum) == 0) {
    chiinp(unum, '_');
    chious(unum, " ");
    c = 0;
  }
  return c;
}

/* Process a keystroke for one-to-one chat. */
static char chat_key(int unum, int c)
{
  int other;
  char key;

  other = VDA(unum)->chat_with;
  key = c & eurmsk;
  if (key == 24) {
    btucli(unum);
    for (other = 0; line_command[other]; other++) chiinp(unum, line_command[other]);
    return 13;
  }
  switch (key) {
  case 13:
    chiout(other, key);
    chiout(other, 10);
    return key;
  case 8:
    chiout(other, key);
    chiout(other, ' ');
    chiout(other, key);
    return key;
  }
  if (key >= ' ') {
    if (!(usrflg[unum] & UFTYPE)) {
      if (uacoff(other)->ansifl & ANSON) chious(other, ansi[VDA(other)->colors[14]]);
      if (uacoff(unum)->ansifl & ANSON) chious(unum, ansi[VDA(unum)->colors[13]]);
      usrflg[unum] |= UFTYPE;
      usrflg[other] &= ~UFTYPE;
    }
    chiout(other, key);
    return key;
  }
  return 0;
}

/* Display the users in the requested channel. */
static void list_users(int chan)
{
  char what[50];
  char *line;

  prfmsg((vda->flags & SETNUM) ? SCNHDR1 : SCNHDR2, ncdate(today()), prntim(4, now()), count_users());
  for (othusn = 0; othusn < nterms; othusn++) {
    if (is_here(othusn) && (!INVIS(othusn) || vda->level == 2)
        && (chan == -1 || VDA(othusn)->chan == chan)) {
      what[0] = '\0';
      if (usrnum != othusn) {
        if (usrflg[othusn] & UFAFK) strcat(what, "AFK ");
        if (vda->chan < NCHANS && (VDA(othusn)->watch[vda->chan / 32] & BIT(vda->chan))
            && VDA(othusn)->chan != vda->chan) strcat(what, "W ");
        if (VDA(othusn)->squelch[usrnum / 32] & BIT(usrnum)) strcat(what, "X ");
        if (VDA(othusn)->nuke[usrnum / 32] & BIT(usrnum)) strcat(what, "N ");
      }
      if (VDA(othusn)->level == 2) strcat(what, "S ");
      else if (VDA(othusn)->level == 0) strcat(what, "new ");
      if (usrflg[othusn] & UFJAIL) strcat(what, "Jailed! ");
      if (INVIS(othusn)) strcat(what, "I ");
      if (vda->squelch[othusn / 32] & BIT(othusn)) strcat(what, "/X ");
      if (vda->nuke[othusn / 32] & BIT(othusn)) strcat(what, "/N ");
      if (VDA(othusn)->chan > INCHAT) strcat(what, "Do not disturb!");
      line = spr("#%02d ", VDA(othusn)->line);
      if (line[4] == ' ') line[4] = '\0';
      if (vda->flags & SETNUM) {
        if (VDA(othusn)->chan > ALONE - 1)
          prfmsg(SCNLIN1, line, "chatting", handle_for(usrnum, othusn), VDA(othusn)->pad, what);
        else prfmsg(SCNLIN1, line, channels[VDA(othusn)->chan].name, handle_for(usrnum, othusn), VDA(othusn)->pad, what);
      }
      else {
        if (VDA(othusn)->chan > ALONE - 1)
          prfmsg(SCNLIN2, "chatting", handle_for(usrnum, othusn), VDA(othusn)->pad, what);
        else prfmsg(SCNLIN2, channels[VDA(othusn)->chan].name, handle_for(usrnum, othusn), VDA(othusn)->pad, what);
      }
    }
  }
  prfmsg((vda->flags & SETNUM) ? SCNFTR1 : SCNFTR2);
}

/* Resolve a typed name to a user and report the match result. */
static char *find_user(char *text, int *unum, int *found)
{
  char *colon;
  char *end;
  char *rest;
  int i, j;
  int n = 0;
  char plain[256];

  rstrin();
  if (ISNUM(text[0])) {
    j = atoi(text);
    for (i = 0; i < nterms; i++) {
      if (is_talking(i) && VDA(i)->line == j) {
        rest = text;
        while (ISNUM(*rest)) rest++;
        while (*rest == ' ') rest++;
        *unum = i;
        INVIS(i) ? (*found = -1) : (*found = 1);
        return rest;
      }
    }
  }
  if ((i = strlen(text)) < 2) {
    *found = 0;
    return rest;
  }
  if ((i = strlen(text)) > 30) i = 30;
  rest = end = text + i;
  colon = NULL;
  i = 0;
  while (!n) {
    while (*end != ' ' && *end != '\0' && end != text) end--;
    if (end == text) break;
    if (*end == ' ') {
      rest = end;
      *rest = '\0';
      i = 1;
    }
    if (end != text) {
      end--;
      if (*end == ':') {
        colon = end;
        *colon = '\0';
      }
    }
    for (j = 0; j < nterms; j++) {
      othuap = uacoff(j);
      if (othuap->userid[0] && is_talking(j)) {
        plain_text(VDA(j)->handle, plain);
        if ((colon && (sameas(text, plain) || sameas(text, othuap->userid)))
            || (!colon && (sameto(text, plain) || sameto(text, othuap->userid)))) {
          *unum = j;
          n++;
        }
      }
    }
    if (colon) {
      *colon = ':';
      colon = NULL;
    }
    if (i) {
      *rest = ' ';
      i = 0;
    }
  }
  *found = n;
  if (n == 1) {
    while (*rest == ' ') rest++;
    if (INVIS(*unum)) *found = -1;
  }
  else if (n > 1) prfmsg(NTEXCT, n);
  return rest;
}

/* Test whether the caller has member access to DialChat. */
static int is_member(void)
{
  if (vda->level == 0) {
    prfmsg(NOACCS);
    return 0;
  }
  return 1;
}

/* Set the user's chat handle and prepare its display forms. */
static void set_handle(int unum, char *handle)
{
  int n, i;
  char text[31];

  stzcpy(VDA(unum)->handle, handle, color_length(handle) + 30);
  for (n = i = strlen(VDA(unum)->handle) - color_length(handle); i < 30; i++) text[i - n] = ' ';
  text[i - n] = '\0';
  stzcpy(VDA(unum)->pad, text, 30);
  strip_colors(VDA(unum)->handle, text);
  stzcpy(VDA(unum)->plain, text, 30);
}

/* Choose the handle representation for the receiving user. */
static char *handle_for(int unum, int other)
{
  return (VDA(unum)->flags & SETCLR) ? VDA(other)->handle : VDA(other)->plain;
}

/* Test the supplied text for control characters. */
#ifdef GCWINNT
static int has_control(UCHAR *text)
#else
static int has_control(unsigned char *text)
#endif
{
#ifdef GCWINNT
  UCHAR *at = text;
#else
  unsigned char *at = text;
#endif

  while (*at) {
    if (*at < ' ') return 1;
    at++;
  }
  return 0;
}

/* Test text for special characters reserved by DialChat. */
#ifdef GCWINNT
static int has_special(UCHAR *text)
#else
static int has_special(unsigned char *text)
#endif
{
#ifdef GCWINNT
  UCHAR *at = text;
#else
  unsigned char *at = text;
#endif

  while (*at) {
    if (*at > '~' || *at == 7) return 1;
    at++;
  }
  return 0;
}

/* Find the length of a color sequence at the start of the text. */
static int color_length(char *text)
{
  int n = 0;
  char *at = text;

  while (*at) {
    if (*at == 27) {
      while (*at != 'm' && *at) {
        n++;
        at++;
      }
      n++;
    }
    else at++;
  }
  return n;
}

/* Copy the display string without its color codes. */
#ifdef GCWINNT
static void plain_text(UCHAR *from, char *to)
#else
static void plain_text(unsigned char *from, char *to)
#endif
{
  int n = 0;
#ifdef GCWINNT
  UCHAR *at = from;
#else
  unsigned char *at = from;
#endif

  while (*at) {
    if (*at == 27) {
      while (*at != 'm' && *at) at++;
    }
    else if (*at >= ' ' && *at < 127) to[n++] = *at;
    if (*at) at++;
  }
  to[n] = '\0';
}

/* Remove color sequences from the source text. */
static void strip_colors(char *from, char *to)
{
  int n = 0;
  char *at = from;

  while (*at) {
    if (*at == 27) {
      while (*at != 'm' && *at) at++;
    }
    else to[n++] = *at;
    if (*at) at++;
  }
  to[n] = '\0';
}

/* Format a count for display with grouping commas. */
#ifdef GCWINNT
static char *with_commas(ULONG number)
#else
static char *with_commas(unsigned long number)
#endif
{
#ifdef GCWINNT
  UCHAR i = 15;
#else
  unsigned char i = 15;
#endif
  char *from;
  char text[17];

  stzcpy(text, ul2as(number), 17);
  from = text + strlen(text) - 1;
  while (from != text) {
    text[i--] = *from;
    if (i % 4 == 0) text[i--] = ',';
    from--;
  }
  text[i] = *from;
  return spr("%s", text + i);
}

/* Process caret color codes in the supplied text. */
static void carets(char *text)
{
  int n;
  char *at, *end;

  rstrin();
  n = 0;
  at = text;
  while (*at && n < config.maxcar[vda->level]) {
    if (*at == '^') {
      n++;
      *at++ = '\r';
      end = at;
      while (*end) end++;
      if (end - input < 255) end[1] = '\0';
      else end--;
      while (end != at) {
        *end = end[-1];
        end--;
      }
      *at = ' ';
    }
    at++;
  }
  parsin();
  rstrin();
}

/* Open the user's settings editor with its current values. */
static void set_command(void)
{
#ifdef GCWINNT
  SHORT i;
#else
  int i;
#endif

  if (sameto(margv[1], "doublespace")) set_flag(SETDBL, DBLON, DBLOFF);
  else if (sameto(margv[1], "beeps")) set_flag(SETBEEP, PBPON, PBPOFF);
  else if (sameto(margv[1], "chat")) set_flag(SETCHAT, CHTON, CHTOFF);
  else if (sameto(margv[1], "echo")) set_flag(SETECHO, ECHON, ECHOFF);
  else if (sameto(margv[1], "color")) set_flag(SETCLR, CLRON, CLROFF);
  else if (sameto(margv[1], "#")) set_flag(SETNUM, NUMON, NUMOFF);
  else if (sameto(margv[1], "actions")) set_flag(SETACT, ACTON, ACTOFF);
  else if (sameto(margv[1], "logons")) set_flag(SETLON, LONON, LONOFF);
  else if (sameto(margv[1], "clrdef")) {
    for (i = 0; i < 20; i++) vda->colors[i] = config.colors[i];
    prfmsg(CLRUSE, "default");
  }
  else if (sameto(margv[1], "channel")) {
    if (margc == 2) {
      prfmsg(LGCHLP);
      return;
    }
    if (ISNUM(margv[2][0])) i = atoi(margv[2]);
    else {
      for (i = 0; i <= JAILCHN; i++) {
        if (sameas(channels[i].name, margv[2])) break;
      }
    }
    if (i >= NPUBLIC || channels[i].name[0] == '\0') {
      prfmsg(LGCNOK);
      return;
    }
    if (!find_channel(&i, 1)) return;
    vda->logon_chan = i;
    prfmsg(LGCOK, channels[i].name);
  }
  else if (sameto(margv[1], "hello")) {
    if (margc == 2) {
      prfmsg(LGNHLP);
      return;
    }
    rstrin();
    stzcpy(vda->hello, margv[2], 60);
    prfmsg(LGNOK, vda->hello);
  }
  else if (sameto(margv[1], "byebye")) {
    if (margc == 2) {
      prfmsg(LGFHLP);
      return;
    }
    rstrin();
    stzcpy(vda->byebye, margv[2], 60);
    prfmsg(LGFOK, vda->byebye);
  }
  else if (sameto(margv[1], "enter")) {
    if (margc == 2) {
      prfmsg(ENTHLP);
      return;
    }
    if (sameto("none", margv[2])) {
      stzcpy(vda->enter, "", 2);
      prfmsg(ENTNUL);
    }
    else {
      stzcpy(vda->enter, margv[2], 10);
      prfmsg(ENTOK, vda->enter);
    }
  }
  else if (sameto(margv[1], "prompt")) {
    if (margc == 2) {
      prfmsg(PRMHLP);
      return;
    }
    if (sameto("none", margv[2])) {
      stzcpy(vda->prompt, "", 2);
      prfmsg(PRMNUL);
    }
    else {
      carets(margv[2]);
      stzcpy(vda->prompt, margv[2], 30);
      prfmsg(PRMOK, vda->prompt);
    }
  }
  else if (sameto(margv[1], "view")) {
    prfmsg(SETHDR);
    prfmsg(SETLIN, "doublespace", (vda->flags & SETDBL) ? "ON" : "OFF");
    prfmsg(SETLIN, "beeps", (vda->flags & SETBEEP) ? "ON" : "OFF");
    prfmsg(SETLIN, "#", (vda->flags & SETNUM) ? "ON" : "OFF");
    prfmsg(SETLIN, "chat", (vda->flags & SETCHAT) ? "ON" : "OFF");
    prfmsg(SETLIN, "echo", (vda->flags & SETECHO) ? "ON" : "OFF");
    prfmsg(SETLIN, "color", (vda->flags & SETCLR) ? "ON" : "OFF");
    prfmsg(SETLIN, "actions", (vda->flags & SETACT) ? "ON" : "OFF");
    prfmsg(SETLIN, "logons", (vda->flags & SETLON) ? "ON" : "OFF");
    prfmsg(SETLIN, "Logon channel:", channels[vda->logon_chan].name);
    prfmsg(SETLIN, "Hello message:", vda->hello);
    prfmsg(SETLIN, "Byebye message:", vda->byebye);
    prfmsg(SETLIN, "Enter command:", vda->enter);
    prfmsg(SETLIN, "Prompt:", vda->prompt);
    prfmsg(SETFTR);
  }
  else prfmsg(SETERR);
}

/* Toggle a user setting and print the resulting status. */
#ifdef GCWINNT
static void set_flag(USHORT flag, int onmsg, int offmsg)
#else
static void set_flag(unsigned flag, int onmsg, int offmsg)
#endif
{
  if (margc > 2 && sameas("on", margv[2])) {
    vda->flags |= flag;
    prfmsg(onmsg);
  }
  else if (margc > 2 && sameto(margv[2], "off")) {
    vda->flags &= ~flag;
    prfmsg(offmsg);
  }
  else prfmsg(ONROFF, margv[1]);
}

/* Remove the caller from DialChat and notify affected users. */
static void leave(void)
{
  int i;
#ifndef GCWINNT
  struct message msg;
#endif

  if (chat_status & STKEYS) btuchi(usrnum, NULL);
  usrflg[usrnum] &= ~UFIN;
  usrflg[usrnum] |= UFLEFT;
  move_user(usrnum, 0);
  if (!INVIS(usrnum)) {
    if (usrflg[usrnum] & UFKILL) tell_all(TOLOGON, usrnum, KILLED, 1, usrnum, NULL, NULL);
    if (usrflg[usrnum] & UFDEATH) tell_all(TOLOGON, usrnum, DWKILL, 1, usrnum, NULL, NULL);
    else if (usrflg[usrnum] & UFZAP) tell_all(TOLOGON, usrnum, ZAPD, 0, usrnum, NULL, NULL);
    else tell_all(TOLOGON, usrnum, LGF, 1, usrnum, vda->byebye, NULL);
    for (i = NPREVS - 2; i >= 0; i--) previous[i + 1] = previous[i];
    stzcpy(previous[0].handle, vda->handle, 256);
    stzcpy(previous[0].userid, vda->userid, UIDSIZ);
    vda->last_time = previous[0].time = now();
    vda->last_date = previous[0].date = today();
  }
  save_user();
#ifndef GCWINNT
  if ((config.actcod == NULL && config.demo_days > 14 && chat_status & STOPEN || today() == config.demo_start)
      && (chat_status & STMAIL) == 0) {
    chat_status |= STMAIL;
    setmem(&msg, sizeof(struct message), 0);
    msg.forum = 0;
    strcpy(msg.to, "INT:dialsoft@jungle.net");
    stlcpy(msg.from, "Sysop", UIDSIZ);
    stlcpy(msg.topic, spr("%s: %s", bturno, version), TPCSIZ);
    msg.flags = NODEL | NOMOD;
    clrprf();
    prf("\rDay #%d.", config.demo_days);
    prf("\r%s (%s - %s)\r", version, ncdate(today()), prntim(4, now()));
    prf("   Name: %s (%s)\r", bbsttl, bturno);
    prf("Company: %s\r", company);
    prf("Address: %s\r", addres1);
    prf("       : %s\r", addres2);
    prf(" Phones: %s\r", dataph);
    prf("       : %s\r", liveph);
    stlcpy(vdatmp, xlttxv(stpans(prfbuf), vdasiz - 1), _txtlen);
    simpsnd(&msg, vdatmp, NULL);
    clrprf();
  }
#endif
}

/* Count the users in the specified discussion channel. */
static int count_channel(int chan)
{
  int i;
#ifdef GCWINNT
  UCHAR n = 0;
#else
  unsigned char n = 0;
#endif

  for (i = 0; i < nterms; i++) {
    if (is_here(i) && VDA(i)->chan == chan) n++;
  }
  return n;
}

/* Count users currently in DialChat. */
static int count_users(void)
{
  int n = 0;

  for (othusn = 0; othusn < nterms; othusn++) {
    if (is_here(othusn) && !INVIS(othusn)) n++;
  }
  return n;
}

/* Report when the caller lacks moderator privileges. */
static int not_moderator(void)
{
  if ((vda->chan <= JAILCHN || channels[vda->chan].moderator != usrnum) && vda->level != 2) {
    prfmsg(NOTMOD);
    return 1;
  }
  return 0;
}

/* Report that the requested operation is unavailable to the caller. */
static int not_allowed(void)
{
  if (not_moderator()) return 1;
  if (othusn == usrnum) {
    prfmsg(NOSELF);
    return 1;
  }
  if (VDA(othusn)->chan != vda->chan) {
    prfmsg(NOTINC);
    return 1;
  }
  return 0;
}

/* Move a user between discussion channels and update session state. */
static void move_user(int unum, int chan)
{
  int from, i;

  from = VDA(unum)->chan;
  VDA(unum)->chan = chan;
  if ((i = VDA(unum)->chat_with) > -1) {
    end_chat(unum);
    end_chat(i);
    tell_user(CHTEXT, i, handle_for(i, unum), NULL, NULL);
    VDA(i)->chan = i + ALONE;
    VDA(i)->chat_with = VDA(unum)->chat_with = -1;
    return;
  }
  if (from <= JAILCHN || from >= ALONE) return;
  if (unum == channels[from].moderator) {
    if (count_channel(from) == 0) {
      channels[from].name[0] = '\0';
      tell_user(CHNDED, unum, NULL, NULL, NULL);
      for (i = 0; i < nterms; i++) VDA(i)->watch[from / 32] &= ~BIT(from);
    }
    else {
      for (i = 0; i < nterms; i++) {
        if (i != unum && is_talking(i) && VDA(i)->chan == from) {
          channels[from].moderator = i;
          tell_channel(from, NEWMOD, i, VDA(i)->handle, NULL, NULL);
          tell_user(NEWMDA, i, NULL, NULL, NULL);
          tell_user(MODLFT, unum, handle_for(unum, i), NULL, NULL);
          break;
        }
      }
      if (i == nterms) {
        channels[from].name[0] = '\0';
        for (i = 0; i < nterms; i++) VDA(i)->watch[from / 32] &= ~BIT(from);
      }
    }
  }
}

/* Join the selected channel after checking access. */
#ifdef GCWINNT
static void join_channel(SHORT chan)
#else
static void join_channel(int chan)
#endif
{
  if (find_channel(&chan, 1)) {
    if (vda->chan != chan) {
      if (vda->chan < NCHANS) tell_all(TOCHAN, usrnum, CHNLEFT, 0, -1, NULL, NULL);
      move_user(usrnum, chan);
      tell_all(TOCHAN, usrnum, CHNJOIN, 0, -1, NULL, NULL);
    }
    prfmsg(CHNCHG, channels[chan].name, channels[chan].topic);
    if (chan > JAILCHN) prfmsg(CHNMOD, handle_for(usrnum, channels[chan].moderator));
  }
}

/* Resolve a typed channel name and optionally report lookup failure. */
#ifdef GCWINNT
static int find_channel(SHORT *chan, int tell)
#else
static int find_channel(int *chan, int tell)
#endif
{
  if (*chan == -1) {
    for (*chan = 0; *chan < NCHANS; (*chan)++) {
      if (sameto(margv[1], channels[*chan].name)) break;
    }
    if (*chan == NCHANS) {
      if (tell) prfmsg(CHNERR);
      return 0;
    }
  }
  else if (*chan < 0 || *chan >= NCHANS || channels[*chan].name[0] == '\0') {
    if (tell) prfmsg(CHNERR);
    return 0;
  }
  if (vda->level != 2) {
    if (!haskey(channels[*chan].key)) {
      if (tell) prfmsg(CHNNXS);
      return 0;
    }
    if (!(channels[*chan].invited[usrnum / 32] & BIT(usrnum)) && *chan > JAILCHN) {
      if (tell) prfmsg(CHNINV);
      return 0;
    }
  }
  return 1;
}

/* Write the current user's persistent DialChat preferences. */
static void save_user(void)
{
#ifdef GCWINNT
  dfaSetBlk(dfaChat);
  if (vda->level && dfaAcqEQ(NULL, usaptr->userid, 0)) dfaUpdateV(vda, strlen(vda->slot) + 1001);
  dfaRstBlk();
#else
  setbtv(dfaChat);
  if (vda->level && acqbtv(NULL, usaptr->userid, 0)) upvbtv(vda, strlen(vda->slot) + 1001);
  rstbtv();
#endif
}

/* Restore the teleconference prompt after a temporary screen. */
static void come_back(void)
{
  if (chat_status & STKEYS) btuchi(usrnum, talk_key);
  btutsw(usrnum, usaptr->scnwid);
  usrptr->substt = SUBTALK;
  usrptr->state = dialstt;
  setmbk(dialmb);
  tell_all(TOLOGON, usrnum, TMPLGN, 1, usrnum, NULL, NULL);
  textusn = usrnum;
}

/* Handle completion of the bulletin slot editor. */
#ifdef GCWINNT
static SHORT slot_done(SHORT save)
#else
static int slot_done(int save)
#endif
{
  char *text;

  come_back();
  if (save == 0) {
#ifdef GCWINNT
    dfaSetBlk(dfaChat);
#else
    setbtv(dfaChat);
#endif
    for (text = vda->slot; *text; text++) {
      if (*text == '\r') *text = '\n';
    }
#ifdef GCWINNT
    if (dfaAcqEQ(NULL, usaptr->userid, 0)) dfaUpdateV(vda, strlen(vda->slot) + 1001);
#else
    if (acqbtv(NULL, usaptr->userid, 0)) upvbtv(vda, strlen(vda->slot) + 1001);
#endif
    prfmsg(MSGSAVD);
    outprf(usrnum);
  }
  return 1;
}

/* Handle completion of the NT text editor. */
#ifdef GCWINNT
static SHORT text_done(SHORT save)
{
  char *text;

  come_back();
  if (save == 0) {
    dfaSetBlk(dfaChat);
    for (text = vda->text; *text; text++) {
      if (*text == '\r') *text = '\n';
    }
    USERREC->last_time = now();
    USERREC->last_date = today();
    stzcpy(USERREC->handle, vda->userid, UIDSIZ);
    stzcpy(USERREC->userid, vda->answers, UIDSIZ);
    stzcpy(USERREC->slot, vda->text, 4001);
    if (dfaAcqEQ(vdatmp, vda->answers, 0)) dfaUpdateV(NULL, strlen(USERREC->slot) + 1001);
    else dfaInsertV(NULL, strlen(USERREC->slot) + 1001);
    prfmsg(MSGSAVD);
    outprf(usrnum);
  }
  return 1;
}

/* Select a bulletin board for the current session. */
static void select_board(SHORT board)
#else
static void select_board(int board)
#endif
{
  if (find_board(&board, 1)) {
    vda->board = board;
    vda->msgnum = 0;
    prfmsg(BBCHG, boards[board].name, boards[board].moderator);
  }
}

/* Resolve the requested bulletin board and optionally report lookup failure. */
#ifdef GCWINNT
static int find_board(SHORT *board, int tell)
#else
static int find_board(int *board, int tell)
#endif
{
  if (*board == -1) {
    for (*board = 0; *board < NBOARDS; (*board)++) {
      if (sameto(margv[1], boards[*board].name)) break;
    }
    if (*board == NBOARDS) {
      if (tell) prfmsg(BBERR);
      return 0;
    }
  }
  else if (*board < 0 || *board >= NBOARDS || boards[*board].name[0] == '\0') {
    if (tell) prfmsg(BBERR);
    return 0;
  }
  if (vda->level == 2 || haskey(boards[*board].key)) return 1;
  if (tell) prfmsg(BBNXS);
  return 0;
}

/* Look up and display a bulletin by number. */
static int read_message(int number)
{
  vda->msgnum = number + 1;
  if (vda->msgnum > vda->last_read[vda->board]) vda->last_read[vda->board] = vda->msgnum;
  itoa(number + 1000, dfaBB->data, 10);
  dfaBB->data[0] = 'A' + vda->board;
#ifdef GCWINNT
  dfaSetBlk(dfaBB);
  if (dfaAcqEQ(NULL, dfaBB->data, 0)) {
#else
  setbtv(dfaBB);
  if (acqbtv(NULL, dfaBB->data, 0)) {
#endif
    dfaBB->data[0] = '#';
    if (BBREC->reply[0] == '\0')
      prfmsg(BBREAD, vda->board, boards[vda->board].topic, BBREC->key, BBREC->userid, BBREC->handle,
             ncdate(BBREC->date), prntim(4, BBREC->time), BBREC->text);
    else prfmsg(BBREADR, vda->board, boards[vda->board].topic, BBREC->key, BBREC->userid, BBREC->handle,
                ncdate(BBREC->date), prntim(4, BBREC->time), BBREC->reply, BBREC->text);
  }
  else {
    if (!(usrflg[usrnum] & UFREAD)) prfmsg(BBNOMS);
    return 0;
  }
  return 1;
}

/* Read unread bulletins in sequence for the selected board. */
static void read_new(void)
{
#ifdef GCWINNT
  UCHAR first;
  SHORT n;
#else
  unsigned char first;
  int n;
#endif

  usrflg[usrnum] |= UFREAD;
  n = 0;
  first = vda->board;
  do {
    if (vda->last_read[vda->board] > boards[vda->board].last + 1)
      vda->last_read[vda->board] = boards[vda->board].last + 1;
    while (vda->last_read[vda->board] > boards[vda->board].last) {
      vda->board++;
      while (vda->board < NBOARDS && !find_board(&vda->board, 0)) vda->board++;
      if (vda->board == NBOARDS) vda->board = 0;
      if (vda->board == first) {
        prfmsg(BBNONMS, n);
        return;
      }
    }
    n = read_message(vda->last_read[vda->board]);
  } while (n == 0);
}

/* Count unread bulletins for the current user. */
#ifdef GCWINNT
static SHORT count_new(void)
#else
static int count_new(void)
#endif
{
#ifdef GCWINNT
  SHORT n, i;
#else
  int n, i;
#endif

  for (n = i = 0; i < NBOARDS; i++) {
    if (find_board(&i, 0)) {
      if (vda->last_read[i] > boards[i].last + 1) vda->last_read[i] = boards[i].last + 1;
      if (vda->last_read[i] <= boards[i].last) n += boards[i].last - vda->last_read[i] + 1;
    }
  }
  return n;
}

/* Delete the requested bulletin from the selected board. */
static void delete_message(int number)
{
#ifdef GCWINNT
  dfaSetBlk(dfaBB);
#else
  setbtv(dfaBB);
#endif
  board_ptr = &boards[vda->board];
  itoa(number + 1000, dfaBB->data, 10);
  dfaBB->data[0] = 'A' + vda->board;
#ifdef GCWINNT
  if (dfaAcqEQ(NULL, dfaBB->data, 0)) {
#else
  if (acqbtv(NULL, dfaBB->data, 0)) {
#endif
    if (number == board_ptr->last) board_ptr->last--;
    dfaBB->data[0] = '#';
    if (vda->level == 2 || sameas(usaptr->userid, BBREC->userid) || sameas(usaptr->userid, board_ptr->moderator)) {
      prfmsg(BDELETD, dfaBB->data, vda->board, board_ptr->name);
#ifdef GCWINNT
      dfaDelete();
#else
      delbtv();
#endif
    }
    else prfmsg(BBNODEL);
  }
  else prfmsg(BBNOMS);
}

/* Remove older bulletins to enforce the board's retention limit. */
static void clean_board(void)
{
#ifdef GCWINNT
  dfaSetBlk(dfaBB);
#else
  setbtv(dfaBB);
#endif
  setmbk(dialmb);
  board_ptr = &boards[vda->del_board];
  if (vda->del_msg <= board_ptr->last) {
    itoa(vda->del_msg + 1000, dfaBB->data, 10);
    dfaBB->data[0] = 'A' + vda->del_board;
#ifdef GCWINNT
    if (dfaAcqEQ(NULL, dfaBB->data, 0)) dfaDelete();
#else
    if (acqbtv(NULL, dfaBB->data, 0)) delbtv();
#endif
    prf(".");
    vda->del_msg++;
  }
  else {
    dfaBB->data[0] = 'A' + vda->del_board;
    dfaBB->data[1] = '\0';
#ifdef GCWINNT
    if (dfaAcqEQ(NULL, dfaBB->data, 0)) {
#else
    if (acqbtv(NULL, dfaBB->data, 0)) {
#endif
      for (othusn = 0; othusn < nterms; othusn++) {
        if (VDA(othusn)->board == vda->del_board) VDA(othusn)->board = 0;
      }
#ifdef GCWINNT
      dfaDelete();
#else
      delbtv();
#endif
      prfmsg(BCDELD, board_ptr->name);
#ifdef GCWINNT
      memset(board_ptr, 0, sizeof(struct board_rec));
#else
      setmem(board_ptr, sizeof(struct board_rec), 0);
#endif
      shocst("DialChat: Bulletin Deleted", "%s deleted %s", usaptr->userid, board_ptr->name);
    }
    stop_polling(usrnum);
  }
  outprf(usrnum);
}

/* Validate the edited value of a user preference. */
static int check_set(int field, char *answer)
{
#ifdef GCWINNT
  SHORT i;
#else
  int i;
#endif

  if (field == 8) {
    if (ISNUM(answer[0])) i = atoi(answer);
    else {
      for (i = 0; i <= JAILCHN; i++) {
        if (sameto(answer, channels[i].name)) break;
      }
    }
    if (i <= JAILCHN && find_channel(&i, 0) && channels[i].name[0]) {
      strcpy(answer, channels[i].name);
      return vfyadn(field, answer);
    }
    strcpy(fsdemg, "You may not logon to that channel!");
    return VFYREJ;
  }
  return vfyadn(field, answer);
}

/* Apply saved user preferences and return from the editor. */
#ifdef GCWINNT
static void set_done(SHORT save)
#else
static void set_done(int save)
#endif
{
  int flags;
#ifdef GCWINNT
  UCHAR i;
#else
  unsigned char i;
#endif

  come_back();
  if (fsdscb->chgcnt == 0 || save == 0) prfmsg(NOCHANGS);
  else {
    flags = 0;
    if (fsdord(0)) flags |= SETDBL;
    if (fsdord(1)) flags |= SETBEEP;
    if (fsdord(2)) flags |= SETCHAT;
    if (fsdord(3)) flags |= SETECHO;
    if (fsdord(4)) flags |= SETNUM;
    if (fsdord(5)) flags |= SETCLR;
    if (fsdord(6)) flags |= SETACT;
    if (fsdord(7)) flags |= SETLON;
    for (i = 0; i <= JAILCHN; i++) {
      if (sameas(fsdnan(8), channels[i].name)) break;
    }
    if (vda->editing[0]) {
      config.flags = flags;
      config.logon_chan = i;
      fsdfxt(9, config.enter, 10);
      fsdfxt(10, config.prompt, 30);
      fsdfxt(11, config.hello, 60);
      fsdfxt(12, config.byebye, 60);
#ifdef GCWINNT
      dfaSetBlk(genbb);
      if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
#else
      setbtv(genbb);
      if (acqbtv(vdatmp, &config, 0)) upvbtv(&config, sizeof(config));
#endif
    }
    else {
      vda->flags = flags;
      vda->logon_chan = i;
      fsdfxt(9, vda->enter, 10);
      fsdfxt(10, vda->prompt, 30);
      fsdfxt(11, vda->hello, 60);
      fsdfxt(12, vda->byebye, 60);
    }
    prfmsg(SETSAVD);
  }
}

/* Apply the saved palette selections to the user's preferences. */
#ifdef GCWINNT
static void color_done(SHORT save)
#else
static void color_done(int save)
#endif
{
  int i;

  come_back();
  if (fsdscb->chgcnt == 0 || save == 0) prfmsg(NOCHANGS);
  else {
    if (vda->editing[0]) {
      for (i = 0; i < 15; i++) config.colors[i] = fsdord(i) + 1;
#ifdef GCWINNT
      dfaSetBlk(genbb);
      if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
#else
      setbtv(genbb);
      if (acqbtv(vdatmp, &config, 0)) upvbtv(&config, sizeof(config));
#endif
    }
    else {
      for (i = 0; i < 15; i++) vda->colors[i] = fsdord(i) + 1;
    }
    prfmsg(SETSAVD);
  }
}

/* Validate an edited bulletin board setting. */
static int check_board(int field, char *answer)
{
  int i;
  char *userid;

  switch (field) {
  case 0:
    for (i = 0; i < NBOARDS; i++) {
      if (i != vda->editing[0] && sameas(answer, boards[i].name)) {
        strcpy(fsdemg, "That bulletin already exists!  Please choose a new name.");
        return VFYREJ;
      }
      else if (ISNUM(answer[0])) {
        strcpy(fsdemg, "Bulletin names can not start with numbers!");
        return VFYREJ;
      }
    }
    break;
  case 2:
    strupr(answer);
    break;
  case 3:
#ifdef GCWINNT
    dfaSetBlk(accbb);
    if (dfaQueryGE(answer, 0)) {
      dfaAbsRec(vdatmp, 0);
#else
    setbtv(accbb);
    if (qgebtv(answer, 0)) {
      gcrbtv(vdatmp, 0);
#endif
      userid = vdatmp;
      stzcpy(answer, userid, UIDSIZ);
    }
    else {
      strcpy(fsdemg, "UserID not found!");
      return VFYREJ;
    }
    break;
  }
  return vfyadn(field, answer);
}

/* Save the bulletin board settings when the editor is accepted. */
#ifdef GCWINNT
static void board_done(SHORT save)
#else
static void board_done(int save)
#endif
{
#ifdef GCWINNT
  UCHAR i;
#else
  unsigned char i;
#endif

  come_back();
  if (fsdscb->chgcnt == 0 || save == 0) prfmsg(NOCHANGS);
  else {
    if (vda->editing[0] == NEWREC) {
      for (i = 0; i < NBOARDS; i++) {
        if (boards[i].name[0] == '\0') break;
      }
      if (i == NBOARDS) {
        prfmsg(BCERR);
        return;
      }
    }
    else i = vda->editing[0];
    board_ptr = &boards[i];
    vda->board = i;
    fsdfxt(0, board_ptr->name, 9);
    fsdfxt(1, board_ptr->topic, 41);
    fsdfxt(2, board_ptr->key, 16);
    fsdfxt(3, board_ptr->moderator, UIDSIZ);
#ifdef GCWINNT
    memset(dfaBB->data, 0, sizeof(struct msg_rec));
#else
    setmem(dfaBB->data, sizeof(struct msg_rec), 0);
#endif
    dfaBB->data[0] = 'A' + i;
    dfaBB->data[1] = '\0';
#ifdef GCWINNT
    memmove(dfaBB->data + 5, board_ptr, sizeof(struct board_rec));
    dfaSetBlk(dfaBB);
    if (dfaAcqEQ(vdatmp, dfaBB->data, 0)) {
      dfaUpdateDup(NULL);
#else
    movmem(board_ptr, dfaBB->data + 5, sizeof(struct board_rec));
    setbtv(dfaBB);
    if (acqbtv(vdatmp, dfaBB->data, 0)) {
      dupdbtv(NULL);
#endif
      shocst("DialChat: Bulletin Modified", "%s modified %s", usaptr->userid, board_ptr->name);
      prfmsg(BCMODD);
    }
    else {
#ifdef GCWINNT
      dfaInsertDup(NULL);
#else
      dinsbtv(NULL);
#endif
      shocst("DialChat: Bulletin Created", "%s created %s", usaptr->userid, board_ptr->name);
      prfmsg(BCCRTD);
    }
  }
}

/* Validate an edited discussion channel setting. */
static int check_channel(int field, char *answer)
{
#ifdef GCWINNT
  UCHAR i;
#else
  unsigned char i;
#endif

  if (field == 0) {
    for (i = 0; i <= JAILCHN; i++) {
      if (i != vda->editing[0] && sameas(answer, channels[i].name)) {
        strcpy(fsdemg, "That channel already exists!  Please choose a new name.");
        return VFYREJ;
      }
      if (ISNUM(answer[0])) {
        strcpy(fsdemg, "Channel names can not start with numbers!");
        return VFYREJ;
      }
    }
  }
  else if (field == 2) return vfyadn(field, strupr(answer));
  return vfyadn(field, answer);
}

/* Save the discussion channel settings when the editor is accepted. */
#ifdef GCWINNT
static void channel_done(SHORT save)
#else
static void channel_done(int save)
#endif
{
#ifdef GCWINNT
  UCHAR i;
#else
  unsigned char i;
#endif

  come_back();
  if (fsdscb->chgcnt == 0 || save == 0) prfmsg(NOCHANGS);
  else {
    if (vda->editing[0] == NEWREC) {
      for (i = 0; i <= JAILCHN; i++) {
        if (channels[i].name[0] == '\0') break;
      }
      if (i == NPUBLIC) {
        prfmsg(PCERR);
        return;
      }
    }
    else i = vda->editing[0];
    channel_ptr = &channels[i];
    fsdfxt(0, channel_ptr->name, 9);
    fsdfxt(1, channel_ptr->topic, 41);
    fsdfxt(2, channel_ptr->key, 16);
    channel_ptr->moderator = -1;
#ifdef GCWINNT
    memset(dfaBB->data, 0, sizeof(struct msg_rec));
#else
    setmem(dfaBB->data, sizeof(struct msg_rec), 0);
#endif
    dfaBB->data[0] = 'a' + i;
    dfaBB->data[1] = '\0';
#ifdef GCWINNT
    memmove(dfaBB->data + 5, channel_ptr, sizeof(struct board_rec));
    dfaSetBlk(dfaBB);
    if (dfaAcqEQ(vdatmp, dfaBB->data, 0)) {
      dfaUpdateDup(NULL);
#else
    movmem(channel_ptr, dfaBB->data + 5, sizeof(struct board_rec));
    setbtv(dfaBB);
    if (acqbtv(vdatmp, dfaBB->data, 0)) {
      dupdbtv(NULL);
#endif
      shocst("DialChat: Channel Modified", "%s modified %s", usaptr->userid, channel_ptr->name);
      prfmsg(PCMODD, channel_ptr->name);
    }
    else {
#ifdef GCWINNT
      dfaInsertDup(NULL);
#else
      dinsbtv(NULL);
#endif
      shocst("DialChat: Channel Created", "%s created %s", usaptr->userid, channel_ptr->name);
      prfmsg(PCRTD, channel_ptr->name);
    }
  }
}

/* Deliver a private message and update the reply state. */
static void send_private(int unum, char *text)
{
  if (is_talking(unum)) {
    vda->last_private = unum;
    if (VDA(unum)->squelch[usrnum / 32] & BIT(usrnum)) prfmsg(SQCD, handle_for(usrnum, unum));
    else {
      vda->stats.privates++;
      totals.privates++;
      if (VDA(unum)->flags & SETBEEP) prfmlt(BEEP);
      tell_all(TOONE, usrnum, PRIVAT, 1, unum, text, NULL);
      if (INVIS(unum)) prfmsg(NOTONL);
      else if (usrflg[unum] & UFAFK) {
        if (VDA(unum)->answers[0] == '\0') prfmsg(AFKSNT, handle_for(usrnum, unum));
        else prfmsg(AFKSNTM, handle_for(usrnum, unum), VDA(unum)->answers);
      }
      else prfmsg(PRISNT, handle_for(usrnum, unum));
    }
  }
  else prfmsg(NOTONL);
}

/* Format and send a catalog message to one user. */
static void tell_user(int msgnum, int unum, char *text1, char *text2, char *text3)
{
  textusn = unum;
  if (VDA(unum)->flags & SETDBL) prfmlt(LNSPCE);
  prfmlt(msgnum, text1, text2, text3);
  if (unum != usrnum) {
    pmlt("\33[0;37m");
    pmlt(VDA(unum)->prompt);
  }
  outmlt(unum);
  clrmlt();
  textusn = usrnum;
}

/* Distribute a message according to its audience and recipient preferences. */
#ifdef GCWINNT
static void tell_all(UCHAR who, UCHAR from, int msgnum, char full, int unum, char *text1, char *text2)
#else
static void tell_all(unsigned char who, unsigned char from, int msgnum, char full, int unum, char *text1, char *text2)
#endif
{
  int i;
  char watching = 0;
#ifdef GCWINNT
  SHORT tell;
#endif
  char *line;
#ifndef GCWINNT
  int tell;
#endif

  if (who == TOTALK || who == TOTALK1) text1 = translate(from, text1);
  if (INVIS(from) && (who == TOLOGON || who == TOCHAN)) return;
  for (i = 0; i < nterms; i++) {
    if (is_talking(i)) {
      tell = i != unum;
      switch (who) {
      case TOLOGON:
        if (tell) tell = VDA(i)->flags & SETLON;
      case TOALL:
        break;
      case TOCHAN:
        if (VDA(from)->chan != VDA(i)->chan || i == from) tell = 0;
        break;
      case TOONE:
        tell = i == unum;
        break;
      case TOACT1:
        tell = i == unum ? VDA(i)->flags & SETACT : 0;
      case TOACT:
        if (tell && who == TOACT) tell = VDA(i)->flags & SETACT;
        if (who == TOACT && i == from) tell = 0;
      case TOTALK1:
        if (who == TOTALK1) tell = i == unum;
      case TOTALK:
        if ((i == from && !(VDA(from)->flags & SETECHO)) || (VDA(i)->nuke[from / 32] & BIT(from))) tell = 0;
        if (tell && VDA(i)->chan != VDA(from)->chan) {
          tell = 0;
          if (VDA(from)->chan < NCHANS && (!(usrflg[i] & UFJAIL) || VDA(i)->level == 2)
              && (VDA(i)->watch[VDA(from)->chan / 32] & BIT(VDA(from)->chan))) {
            watching = tell = 1;
          }
        }
        break;
      }
      if (tell) {
        textusn = i;
        if (VDA(i)->flags & SETDBL) prfmlt(LNSPCE);
        if (who < TOACT) {
          line = spr("#%02d ", VDA(from)->line);
          if (line[3] == ' ') line[3] = '\0';
          if (line[4] == ' ') line[4] = '\0';
          if (!(VDA(i)->flags & SETNUM)) line[0] = '\0';
        }
        if (watching) {
          if (who >= TOACT) prfmlt(WATACT, channels[VDA(from)->chan].name, text1, text2);
          else prfmlt(msgnum + 1, channels[VDA(from)->chan].name, line, config.left[VDA(from)->level],
                      handle_for(i, from), config.right[VDA(from)->level], text1, text2);
          watching = 0;
        }
        else if (who >= TOACT) prfmlt(msgnum, text1, text2);
        else if (full)
          prfmlt(msgnum, line, config.left[VDA(from)->level], handle_for(i, from), config.right[VDA(from)->level],
                 text1, text2);
        else prfmlt(msgnum, handle_for(i, from), text1, text2);
        if (i != from) {
          pmlt("\33[0;37m");
          pmlt(VDA(i)->prompt);
        }
        outmlt(i);
        clrmlt();
      }
    }
  }
  textusn = usrnum;
}

/* Send a catalog message to users in the specified channel. */
static void tell_channel(int chan, int msgnum, int except, char *text1, char *text2, char *text3)
{
  int i;

  for (i = 0; i < nterms; i++) {
    if (is_talking(i) && i != except && VDA(i)->chan == chan) {
      if (VDA(i)->flags & SETDBL) prfmlt(LNSPCE);
      textusn = i;
      prfmlt(msgnum, text1, text2, text3);
      pmlt("\33[0;37m");
      pmlt(VDA(i)->prompt);
      outmlt(i);
      clrmlt();
    }
  }
  textusn = usrnum;
}

/* Display the commands in the action editor. */
static void action_menu(void)
{
  prfmsg(ACTMENU);
  prfmsg(ACTPRM);
}

/* Print the prompt for the action editor. */
static void action_prompt(void)
{
  prfmsg(ACTPRM);
  usrptr->substt = SUBACT;
}

/* Dispatch a command entered at the action editor prompt. */
static void action_command(void)
{
  if (margc == 0) {
    if (usrptr->flags & INJOIP) prfmsg(ACTPRM);
    else action_menu();
  }
  else switch (cncchr()) {
  case '?':
    action_menu();
    break;
  case 'A':
    fsdroom(FSDACT10, action_spec, 1);
    sprintf(vdatmp, action_fmt, "action", '\0', "", '\0', "Message", '\0', "Response", '\0', "Message", '\0', "Response",
            '\0');
    vda->editing[0] = '\0';
    fsdapr(vda->answers, 4096, vdatmp);
    fsdbkg(fsdrft());
    fsdego(check_action, action_done);
    break;
  case 'E':
    prfmsg(ACTEDIT);
    usrptr->substt = SUBEDIT;
    break;
  case 'D':
    prfmsg(ACTDEL);
    usrptr->substt = SUBDEL;
    break;
  case 'L':
    list_actions();
    action_prompt();
    break;
  default:
    prfmsg(ACTNOSU);
    cncall();
    action_prompt();
  }
}

/* Select the action record to create or edit. */
static void action_edit(void)
{
  if (margc == 0) prfmsg(ACTEDIT);
  else if (sameas(nxtcmd, "?")) {
    list_actions();
    prfmsg(ACTEDIT);
  }
  else {
    stzcpy(ACTREC->name, strlwr(cncall()), ACTSIZ);
#ifdef GCWINNT
    if (dfaAcqEQ(NULL, ACTREC->name, 0)) {
#else
    if (acqbtv(NULL, ACTREC->name, 0)) {
#endif
      stzcpy(vda->editing, ACTREC->name, UIDSIZ);
      fsdroom(FSDACT10, action_spec, 1);
      sprintf(vdatmp, action_fmt, ACTREC->name, '\0', ACTREC->key, '\0', ACTREC->target, '\0', ACTREC->response, '\0',
              ACTREC->all_target, '\0', ACTREC->all_response, '\0');
      fsdapr(vda->answers, 4096, vdatmp);
      fsdbkg(fsdrft());
      fsdego(check_action, action_done);
    }
    else {
      prfmsg(ACTNXST);
      prfmsg(ACTEDIT);
    }
  }
  cncall();
}

/* Select an action and prompt for confirmation. */
static void action_delete(void)
{
  if (margc == 0) prfmsg(ACTDEL);
  else if (sameas(nxtcmd, "?")) {
    list_actions();
    prfmsg(ACTEDIT);
  }
  else {
    stzcpy(vda->editing, strlwr(cncall()), ACTSIZ);
#ifdef GCWINNT
    if (dfaAcqEQ(NULL, vda->editing, 0)) {
#else
    if (acqbtv(NULL, vda->editing, 0)) {
#endif
      usrptr->substt = SUBSURE;
      prfmsg(ACTRUSR, vda->editing);
    }
    else {
      prfmsg(ACTNXST);
      prfmsg(ACTDEL);
    }
  }
  cncall();
}

/* Handle the confirmation response for action deletion. */
static void action_sure(void)
{
#ifdef GCWINNT
  UCHAR i;
#else
  unsigned char i;
#endif

  if (margc == 0 || sameas(nxtcmd, "?")) prfmsg(ACTRUSR, vda->editing);
  else if (cncyesno() == 'Y') {
#ifdef GCWINNT
    if (dfaAcqEQ(NULL, vda->editing, 0)) {
      dfaDelete();
#else
    if (acqbtv(NULL, vda->editing, 0)) {
      delbtv();
#endif
      for (i = 0; i < nactions; i++) {
        if (sameas(vda->editing, &actions[i * ACTSIZ])) break;
      }
      stzcpy(&actions[i * ACTSIZ], "~~~~~~~~", ACTSIZ);
      sort_actions();
      nactions--;
    }
    prfmsg(ACTDELD);
    action_prompt();
  }
  else action_prompt();
  cncall();
}

/* Save an accepted action edit and return to the action menu. */
#ifdef GCWINNT
static void action_done(SHORT save)
#else
static void action_done(int save)
#endif
{
#ifdef GCWINNT
  UCHAR i;
#else
  unsigned char i;
#endif

  setmbk(dialmb);
#ifdef GCWINNT
  dfaSetBlk(dfaAct);
#else
  setbtv(dfaAct);
#endif
  if (fsdscb->chgcnt == 0 || save == 0) prfmsg(NOCHANGS);
  else {
    fsdfxt(0, ACTREC->name, 8);
    fsdfxt(1, ACTREC->key, 15);
    fsdfxt(2, ACTREC->target, 76);
    fsdfxt(3, ACTREC->response, 76);
    fsdfxt(4, ACTREC->all_target, 76);
    fsdfxt(5, ACTREC->all_response, 76);
    if (vda->editing[0]) {
      if (sameas(vda->editing, ACTREC->name)) {
#ifdef GCWINNT
        dfaAcqEQ(vdatmp, vda->editing, 0);
        dfaUpdateDup(NULL);
#else
        acqbtv(vdatmp, vda->editing, 0);
        dupdbtv(NULL);
#endif
      }
      else {
#ifdef GCWINNT
        dfaInsertDup(NULL);
#else
        dinsbtv(NULL);
#endif
        for (i = 0; i < nactions; i++) {
          if (sameas(vda->editing, &actions[i * ACTSIZ])) {
            stzcpy(&actions[i * ACTSIZ], ACTREC->name, ACTSIZ);
            sort_actions();
            break;
          }
        }
#ifdef GCWINNT
        if (dfaAcqEQ(vdatmp, vda->editing, 0)) dfaDelete();
#else
        if (acqbtv(vdatmp, vda->editing, 0)) delbtv();
#endif
      }
    }
    else {
      stzcpy(&actions[nactions * ACTSIZ], ACTREC->name, strlen(ACTREC->name) + 1);
      nactions++;
      sort_actions();
#ifdef GCWINNT
      dfaInsertDup(NULL);
#else
      dinsbtv(NULL);
#endif
    }
    prfmsg(ACTSAVD);
  }
  usrptr->state = dialstt;
  usrptr->substt = SUBACT;
  action_prompt();
}

/* Validate an edited action field. */
static int check_action(int field, char *answer)
{
  switch (field) {
  case 0:
#ifdef GCWINNT
    dfaSetBlk(dfaAct);
    if (dfaAcqEQ(NULL, answer, 0) && !sameas(vda->editing, answer)) {
#else
    setbtv(dfaAct);
    if (acqbtv(NULL, answer, 0) && !sameas(vda->editing, answer)) {
#endif
      strcpy(fsdemg, "That action already exists!  Please choose a new name.");
      return VFYREJ;
    }
    return vfyadn(field, strlwr(answer));
  case 1:
    return vfyadn(field, strupr(answer));
  case 4:
  case 5:
    if (samein("%t", answer) || samein("%h", answer) || samein("%e", answer)) {
      strcpy(fsdemg, "This message does not support a TO field!");
      return VFYREJ;
    }
  }
  return vfyadn(field, answer);
}

/* Expand action template placeholders for display to the recipient. */
static void action_text(char *to, char *text, int you)
{
#ifdef GCWINNT
  UCHAR n;
#else
  unsigned char n;
#endif
  char *from = text;

  to[0] = '\0';
  while (*from) {
    if (*from == '%') {
      from++;
      switch (*from) {
      case '\0':
        return;
      case 'f':
        strcat(to, vda->plain);
        break;
      case 't':
        if (you) strcat(to, "you");
        else strcat(to, VDA(othusn)->plain);
        break;
      case 'F':
        strcat(to, usaptr->sex == 'M' ? "his" : "her");
        break;
      case 'T':
        othuap = uacoff(othusn);
        if (you) strcat(to, "your");
        else strcat(to, othuap->sex == 'M' ? "his" : "her");
        break;
      case 'I':
        strcat(to, usaptr->sex == 'M' ? "him" : "her");
        break;
      case 'H':
        othuap = uacoff(othusn);
        if (you) strcat(to, "you");
        else strcat(to, othuap->sex == 'M' ? "him" : "her");
        break;
      case 'E':
        othuap = uacoff(othusn);
        if (you) strcat(to, "you");
        else strcat(to, othuap->sex == 'M' ? "he" : "she");
        break;
      }
    }
    else {
      to[n = strlen(to)] = *from;
      to[n + 1] = '\0';
    }
    from++;
  }
}

/* List the available chat actions. */
static void list_actions(void)
{
#ifdef GCWINNT
  UCHAR i;
#else
  unsigned char i;
#endif

  prfmsg(ACTHDR);
  for (i = 0; i < nactions; i++) {
    prfmsg(ACTLN, &actions[i * ACTSIZ]);
    if ((i + 1) % 8 == 0) prf("\n");
  }
  prfmsg(ACTFTR);
}

/* Order the in-memory action list for display and lookup. */
static void sort_actions(void)
{
#ifdef GCWINNT
  UCHAR i, j;
#else
  unsigned char i, j;
#endif

  for (i = 0; i < nactions - 1; i++) {
    for (j = i + 1; j < nactions; j++) {
      if (strcmp(&actions[i * ACTSIZ], &actions[j * ACTSIZ]) > 0) {
#ifdef GCWINNT
        memmove(&actions[256 * ACTSIZ], &actions[i * ACTSIZ], ACTSIZ);
        memmove(&actions[i * ACTSIZ], &actions[j * ACTSIZ], ACTSIZ);
        memmove(&actions[j * ACTSIZ], &actions[256 * ACTSIZ], ACTSIZ);
#else
        movmem(&actions[i * ACTSIZ], &actions[256 * ACTSIZ], ACTSIZ);
        movmem(&actions[j * ACTSIZ], &actions[i * ACTSIZ], ACTSIZ);
        movmem(&actions[256 * ACTSIZ], &actions[j * ACTSIZ], ACTSIZ);
#endif
      }
    }
  }
}

/* Open the operator configuration editor. */
static void edit_config(void)
{
  char marks[6][2];

#ifdef GCWINNT
  memset(marks, 0, sizeof(marks));
#else
  setmem(marks, sizeof(marks), 0);
#endif
  marks[0][0] = config.left[0];
  marks[1][0] = config.right[0];
  marks[2][0] = config.left[1];
  marks[3][0] = config.right[1];
  marks[4][0] = config.left[2];
  marks[5][0] = config.right[2];
  fsdroom(CNF12, config_spec, 1);
  sprintf(vdatmp, config_fmt, config.actcod, '\0', config.sysop_key, '\0', config.normal_key, '\0', config.idiot_key,
          '\0', config.scan_cmd, '\0', config.chix_cmd, '\0', config.guys_cmd, '\0', marks[0], '\0', marks[1], '\0',
          marks[2], '\0', marks[3], '\0', marks[4], '\0', marks[5], '\0', config.maxcar[0], '\0', config.maxcar[1],
          '\0', config.maxlin[0], '\0', config.maxlin[1], '\0', (config.options & OPTTIME) ? "YES" : "NO", '\0',
          config.time_limit, '\0', (config.options & OPTLOG) ? "YES" : "NO", '\0', config.action_key, '\0');
  fsdapr(vda->answers, 4096, vdatmp);
  fsdbkg(fsdrft());
  if (config.actcod[0]) fsdscb->flddat[0].flags |= FFFAVD;
  fsdego(check_config, config_done);
}

/* Validate a field in the operator configuration editor. */
static int check_config(int field, char *answer)
{
  switch (field) {
  case 0:
    if (answer[0] != '\0') {
      strupr(answer);
      if (bad_codes < 3 && check_code(answer)) {
        chat_status |= STOPEN;
        chat_status &= ~STDEMO;
        strcpy(fsdemg, "Thank you for registering!");
        fsdscb->flddat[0].flags |= FFFAVD;
        break;
      }
      bad_codes++;
      switch (bad_codes) {
      case 1:
        strcpy(fsdemg, "Invalid activation code #1!");
        break;
      case 2:
        strcpy(fsdemg, "Invalid activation code #2!");
        break;
      case 3:
        strcpy(fsdemg, "Invalid activation code #3!");
        break;
      case 4:
        strcpy(fsdemg, "Sorry, three strikes and your OUT!  Please don't try to hack activation codes!");
        fsdscb->flddat[0].flags |= FFFAVD;
        break;
      case 5:
        strcpy(fsdemg, "I would give up if I were you.");
        break;
      case 6:
        strcpy(fsdemg, "How would you like it if I hacked your password?");
        break;
      case 7:
        strcpy(fsdemg, "I'll format your hard drive on the next invalid code.");
        break;
      case 8:
        strcpy(fsdemg, "Formatting...");
        break;
      case 9:
        strcpy(fsdemg, "Some kids will just never learn...");
        bad_codes = 3;
        break;
      }
      return VFYREJ;
    }
    break;
  case 1:
  case 2:
  case 3:
  case 20:
    strupr(answer);
    break;
  case 4:
  case 5:
  case 6:
    strlwr(answer);
    break;
  }
  return vfyadn(field, answer);
}

/* Apply accepted operator settings and save the configuration. */
#ifdef GCWINNT
static void config_done(SHORT save)
#else
static void config_done(int save)
#endif
{
  char text[3];

  come_back();
  if (fsdscb->chgcnt == 0 || save == 0) prfmsg(NOCHANGS);
  else {
    prfmsg(SETSAVD);
    fsdfxt(0, config.actcod, 8);
    fsdfxt(1, config.sysop_key, 16);
    fsdfxt(2, config.normal_key, 16);
    fsdfxt(3, config.idiot_key, 16);
    fsdfxt(4, config.scan_cmd, 16);
    fsdfxt(5, config.chix_cmd, 16);
    fsdfxt(6, config.guys_cmd, 16);
    fsdfxt(7, text, 3);
    config.left[0] = text[0];
    fsdfxt(8, text, 3);
    config.right[0] = text[0];
    fsdfxt(9, text, 3);
    config.left[1] = text[0];
    fsdfxt(10, text, 3);
    config.right[1] = text[0];
    fsdfxt(11, text, 3);
    config.left[2] = text[0];
    fsdfxt(12, text, 3);
    config.right[2] = text[0];
    config.maxcar[1] = atoi(fsdnan(14));
    config.maxlin[0] = atoi(fsdnan(15));
    config.maxlin[1] = atoi(fsdnan(16));
    setflag(fsdord(17), config.options, OPTTIME);
    config.time_limit = atoi(fsdnan(18));
    setflag(fsdord(19), config.options, OPTLOG);
    fsdfxt(20, config.action_key, 16);
#ifdef GCWINNT
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
#else
    setbtv(genbb);
    if (acqbtv(vdatmp, &config, 0)) upvbtv(&config, sizeof(config));
#endif
    if (config.options & OPTLOG) mkdir("DIALCHAT");
  }
}

/* Save changes to the configured restricted words. */
#ifdef GCWINNT
static void words_done(SHORT save)
#else
static void words_done(int save)
#endif
{
#ifdef GCWINNT
  UCHAR i;
#else
  unsigned char i;
#endif

  come_back();
  if (fsdscb->chgcnt == 0 || save == 0) prfmsg(NOCHANGS);
  else {
    fsdfxt(0, config.word_key, 16);
    strupr(config.word_key);
    for (i = 0; i < NWORDS; i++) fsdfxt(i + 1, config.words[i], 16);
#ifdef GCWINNT
    dfaSetBlk(genbb);
    if (dfaAcqEQ(vdatmp, &config, 0)) dfaUpdateV(&config, sizeof(config));
#else
    setbtv(genbb);
    if (acqbtv(vdatmp, &config, 0)) upvbtv(&config, sizeof(config));
#endif
    prfmsg(SETSAVD);
  }
}

/* Set up a private chat with the selected channel. */
static void start_chat(int unum)
{
  othuap = uacoff(unum);
  btuchi(unum, chat_key);
#ifdef GCWINNT
  usroff(unum)->substt = SUBCHAT;
  usroff(unum)->flags |= NOGLOB;
#else
  user[unum].substt = SUBCHAT;
  user[unum].flags |= NOGLOB;
#endif
  usrflg[unum] &= ~UFTYPE;
  btucli(unum);
  btumil(unum, -(othuap->scnwid - 1));
}

/* Tear down the private chat and restore channel state. */
static void end_chat(int unum)
{
  othuap = uacoff(unum);
  if (chat_status & STKEYS) btuchi(unum, talk_key);
  else btuchi(unum, NULL);
#ifdef GCWINNT
  usroff(unum)->substt = SUBTALK;
  usroff(unum)->flags &= ~NOGLOB;
#else
  user[unum].substt = SUBTALK;
  user[unum].flags &= ~NOGLOB;
#endif
  btumil(unum, 255);
}

/* Load replacement phrases from the translation file. */
static void load_phrases(void)
{
  FILE *fp;
  int n = 0;
  char line[256];

  if ((fp = fopen("DIALCHAT.XLT", "rt")) != NULL) {
    while (fgets(line, 128, fp) && n < NXLATS) {
      if (strlen(line) >= 4) {
        stzcpy(&phrases[n * XLATSIZ], line, XLATSIZ);
        n++;
      }
    }
    fclose(fp);
    prf("\nLoaded DIALCHAT.XLT\n");
  }
}
