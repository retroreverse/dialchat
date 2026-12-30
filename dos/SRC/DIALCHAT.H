/****************************************************************************/
/*     File: DIALCHAT.H                                                     */
/*  Purpose: DialChat - records, flags and prototypes                       */
/****************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "fsdbbs.h"
#include "datutils.h"
#include "gme.h"
#include "dialmsg.h"

#define NCHANS   50            /* channels, open and private               */
#define NPUBLIC  21            /* channels kept in the database            */
#define JAILCHN  20            /* the jail, the last of them               */
#define NBOARDS  26            /* bulletin boards, /b                      */
#define NPREVS   20            /* users listed by /sp                      */
#define NWORDS   10            /* DeathWords                               */
#define NXLATS   300           /* phrases of DIALCHAT.XLT                  */
#define XLATSIZ  70            /* length of one                            */
#define ACTSIZ   9             /* length of an action's name               */
#define NEWREC   100           /* chat_vda.editing: a new channel or board */

#define ALONE    1000          /* added to chat_vda.chan in a chat         */
#define INCHAT   2000          /* the same, both users in it               */

                               /* chat_status                              */
#define STDEMO   1             /*   not registered                         */
#define STOPEN   2             /*   registered or demo still running       */
#define STLOCK   4             /*   closed by /lock                        */
#define STKEYS   8             /*   DialChat handles the hot keys itself   */
#define STLOOK   16            /*   looked for DialSoft HotKeys            */
#define STMAIL   32            /*   mailed the notice to DialSoft          */

                               /* usrflg[]                                 */
#define UFIN     0x0001        /*   in teleconference                      */
#define UFLEFT   0x0002        /*   has just left it                       */
#define UFZAP    0x0004        /*   zapped by a sysop                      */
#define UFKILL   0x0008        /*   killed by a sysop                      */
#define UFDEATH  0x0010        /*   said a DeathWord                       */
#define UFTIME   0x0020        /*   out of time                            */
#define UFTYPE   0x0040        /*   typed last in a chat                   */
#define UFNOINJ  0x0080        /*   NOINJO was set before the listing      */
#define UFJAIL   0x0100        /*   jailed                                 */
#define UFAFK    0x0200        /*   away from keyboard                     */
#define UFNOAFK  0x0400        /*   do not announce that again             */
#define UFREAD   0x0800        /*   reading new bulletins                  */
#define UFCOLOR  0x1000        /*   picked a color with TAB                */

                               /* config_rec.options                       */
#define OPTLOG   1             /*   keep a log                             */
#define OPTTIME  2             /*   limit the time of non-members          */

                               /* chat_vda.flags                           */
#define SETDBL   0x0001        /*   double spacing                         */
#define SETCHAT  0x0004        /*   accepts chat requests                  */
#define SETECHO  0x0008        /*   sees what he says                      */
#define SETBEEP  0x0010        /*   beep on private messages               */
#define SETACT   0x0020        /*   sees actions                           */
#define SETCLR   0x0040        /*   sees colors in handles                 */
#define SETNUM   0x0080        /*   sees line numbers                      */
#define SETLON   0x0100        /*   sees logons and logoffs                */

                               /* who sees a line, see tell_all()          */
#define TOALL    1             /*   everybody                              */
#define TOLOGON  2             /*   everybody who wants to see logons      */
#define TOONE    3             /*   one user                               */
#define TOTALK   4             /*   the channel, and who watches it        */
#define TOCHAN   5             /*   the channel                            */
#define TOTALK1  6             /*   one user, as in TOTALK                 */
#define TOACT    20            /*   the channel: an action                 */
#define TOACT1   21            /*   one user: an action                    */

                               /* substates                                */
#define SUBLIST  1             /*   listing the members                    */
#define SUBZAP   99            /*   out                                    */
#define SUBACT   101           /*   action editor                          */
#define SUBBLK   102           /*     after a listing                      */
#define SUBEDIT  110           /*     name of the action to edit           */
#define SUBDEL   130           /*     name of the action to delete         */
#define SUBSURE  131           /*     sure?                                */
#define SUBCHAT  999           /*   one-on-one chat                        */
#define SUBTALK  1000          /*   teleconference                         */

struct config_rec {            /* configuration, in the generic database   */
  char userid[30];
  char module_name[25];
  unsigned demo_start;
  unsigned demo_last;
  int demo_days;
  char actcod[8];
  unsigned options;
  char sysop_key[16];
  char normal_key[16];
  char idiot_key[16];
  char scan_cmd[16];
  char left[3];                /* brackets of new users, members, sysops   */
  char right[3];
  unsigned char maxcar[3];             /* carets in a line                         */
  unsigned char maxlin[3];             /* lines in 2 seconds                       */
  int time_limit;
  char chix_cmd[16];
  char guys_cmd[16];
  int spare1;
  char enter[10];              /* defaults of new users                    */
  char hello[60];
  char byebye[60];
  char prompt[30];
  unsigned char logon_chan;
  unsigned flags;
  char word_key[16];
  char words[NWORDS][16];
  unsigned char colors[20];
  char action_key[16];
  char spare[467];
};

struct stats {                 /* /jff                                     */
  unsigned long words;
  unsigned long spoken;
  unsigned long chars;
  unsigned long privates;
  unsigned long seconds;
  unsigned long spare[5];
};

struct chat_vda {              /* volatile data; the first part is stored  */
  char userid[30];
  char handle[256];
  char hello[60];
  char byebye[60];
  unsigned flags;
  unsigned char logon_chan;
  unsigned long watch[8];
  unsigned last_date;
  unsigned last_time;
  char summary[256];
  unsigned char colors[20];
  int last_read[NBOARDS];
  char enter[10];
  char prompt[30];
  struct stats stats;
  char spare[147];
  char slot[4001];
                               /* not stored                               */
  char pad[30];
  char plain[30];
  int line;
  char level;                  /* 0 new user, 1 member, 2 sysop            */
  int board;
  int chan;
  int msgnum;
  int last_private;
  unsigned seconds;
  int chat_request;
  int chat_with;
  unsigned long squelch[8];
  unsigned long nuke[8];
  unsigned char lines;
  unsigned char color;
  unsigned char color_pos[21];
  unsigned char ncolors;
  unsigned char spare2;
  long list_pos;
  int del_msg;
  unsigned char del_board;
  char editing[10];
  char answers[250];           /* also the AFK message and edited User-ID  */
  char text[8192];
};

struct channel_rec {
  char name[9];
  char topic[41];
  char key[16];
  int moderator;
  unsigned long invited[8];
};

struct board_rec {
  char name[9];
  char topic[41];
  char key[16];
  int last;
  int spare;
  char moderator[30];
  int max;
};

struct msg_rec {               /* DIALBB.DAT                               */
  char key[5];
  char userid[32];
  char handle[256];
  unsigned date;
  unsigned time;
  char text[256];
  char reply[467];
};

struct action_rec {            /* DIALACT.DAT                              */
  char name[ACTSIZ];
  char key[15];
  char target[76];
  char response[76];
  char all_target[76];
  char all_response[76];
  char spare[5];
};

struct prev_rec {              /* users who left                           */
  char userid[30];
  char handle[256];
  unsigned time;
  unsigned date;
};

                               /* colors, see ansi[]                       */
#define BLACK    0
#define BLUE     1
#define GREEN    2
#define CYAN     3
#define RED      4
#define MAGENTA  5
#define BROWN    6
#define GRAY     7
#define MDGRAY   8
#define LTBLUE   9
#define LTGREEN  10
#define LTCYAN   11
#define LTRED    12
#define PINK     13
#define YELLOW   14
#define WHITE    15

#define vda     ((struct chat_vda *)vdaptr)
#define VDA(n)  ((struct chat_vda *)vdaoff(n))
#define USERREC ((struct chat_vda *)dfaChat->data)
#define BBREC   ((struct msg_rec *)dfaBB->data)
#define ACTREC  ((struct action_rec *)dfaAct->data)

#define BIT(n)  (1L << ((n) & 31))
#define INVIS(n) ((user[n].flags & INVISB) ? 1 : 0)
#define setflag(on, word, flag) ((on) ? ((word) |= (flag)) : ((word) &= ~(flag)))
#define ISNUM(c) isdigit((unsigned char)(c))

extern BTVFILE *dfaBB;
extern char *phrases;
extern struct config_rec config;
extern struct channel_rec *channels;

int check_code(char *answer);                       /* ACTIVATE.C */
char *translate(int unum, char *text);              /* DIALXLT.C */
