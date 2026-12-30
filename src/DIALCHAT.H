/****************************************************************************/
/*     File: DIALCHAT.H                                                     */
/*  Purpose: DialChat - records, flags and prototypes                       */
#ifdef GCWINNT
/*     Note: keep the squares.  BCC32 5.0 takes the alignment of text[3] in */
/*           config_done() from a byte of this file (see HANDOFF.md)        */
#endif
/****************************************************************************/
#ifndef GCWINNT

#include "gcomm.h"
#include "majorbbs.h"
#include "fsdbbs.h"
#include "datutils.h"
#include "gme.h"
#include "dialmsg.h"
#endif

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

#ifdef GCWINNT
/* þþþþþþþþþþþþ chat_status þþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþ */
#else
                               /* chat_status                              */
#endif
#define STDEMO   1             /*   not registered                         */
#define STOPEN   2             /*   registered or demo still running       */
#define STLOCK   4             /*   closed by /lock                        */
#define STKEYS   8             /*   DialChat handles the hot keys itself   */
#define STLOOK   16            /*   looked for DialSoft HotKeys            */
#ifndef GCWINNT
#define STMAIL   32            /*   mailed the notice to DialSoft          */
#endif

#ifdef GCWINNT
/* þþþþþþþþþþþþ usrflg[] þþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþ */
#else
                               /* usrflg[]                                 */
#endif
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

#ifdef GCWINNT
/* þþþþþþþþþþþþ config_rec.options þþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþ */
#else
                               /* config_rec.options                       */
#endif
#define OPTLOG   1             /*   keep a log                             */
#define OPTTIME  2             /*   limit the time of non-members          */

#ifdef GCWINNT
/* þþþþþþþþþþþþ chat_vda.flags þþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþ */
#else
                               /* chat_vda.flags                           */
#endif
#define SETDBL   0x0001        /*   double spacing                         */
#define SETCHAT  0x0004        /*   accepts chat requests                  */
#define SETECHO  0x0008        /*   sees what he says                      */
#define SETBEEP  0x0010        /*   beep on private messages               */
#define SETACT   0x0020        /*   sees actions                           */
#define SETCLR   0x0040        /*   sees colors in handles                 */
#define SETNUM   0x0080        /*   sees line numbers                      */
#define SETLON   0x0100        /*   sees logons and logoffs                */

#ifdef GCWINNT
/* þþþþþþþþþþþþ who sees a line, see tell_all() þþþþþþþþþþþþþþþþþþþþþþþþþþþ */
#else
                               /* who sees a line, see tell_all()          */
#endif
#define TOALL    1             /*   everybody                              */
#define TOLOGON  2             /*   everybody who wants to see logons      */
#define TOONE    3             /*   one user                               */
#define TOTALK   4             /*   the channel, and who watches it        */
#define TOCHAN   5             /*   the channel                            */
#define TOTALK1  6             /*   one user, as in TOTALK                 */
#define TOACT    20            /*   the channel: an action                 */
#define TOACT1   21            /*   one user: an action                    */

#ifdef GCWINNT
/* þþþþþþþþþþþþ substates þþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþ */
#else
                               /* substates                                */
#endif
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
#ifdef GCWINNT
  USHORT demo_start;
  USHORT demo_last;
  SHORT demo_days;
#else
  unsigned demo_start;
  unsigned demo_last;
  int demo_days;
#endif
  char actcod[8];
#ifdef GCWINNT
  SHORT options;
#else
  unsigned options;
#endif
  char sysop_key[16];
  char normal_key[16];
  char idiot_key[16];
  char scan_cmd[16];
  char left[3];                /* brackets of new users, members, sysops   */
  char right[3];
#ifdef GCWINNT
  UCHAR maxcar[3];             /* carets in a line                         */
  UCHAR maxlin[3];             /* lines in 2 seconds                       */
  SHORT time_limit;
#else
  unsigned char maxcar[3];             /* carets in a line                         */
  unsigned char maxlin[3];             /* lines in 2 seconds                       */
  int time_limit;
#endif
  char chix_cmd[16];
  char guys_cmd[16];
#ifdef GCWINNT
  SHORT spare1;
#else
  int spare1;
#endif
  char enter[10];              /* defaults of new users                    */
  char hello[60];
  char byebye[60];
  char prompt[30];
#ifdef GCWINNT
  UCHAR logon_chan;
  USHORT flags;
#else
  unsigned char logon_chan;
  unsigned flags;
#endif
  char word_key[16];
  char words[NWORDS][16];
#ifdef GCWINNT
  UCHAR colors[20];
#else
  unsigned char colors[20];
#endif
  char action_key[16];
  char spare[467];
};

struct stats {                 /* /jff                                     */
#ifdef GCWINNT
  ULONG words;
  ULONG spoken;
  ULONG chars;
  ULONG privates;
  ULONG seconds;
  ULONG spare[5];
#else
  unsigned long words;
  unsigned long spoken;
  unsigned long chars;
  unsigned long privates;
  unsigned long seconds;
  unsigned long spare[5];
#endif
};

struct chat_vda {              /* volatile data; the first part is stored  */
  char userid[30];
  char handle[256];
  char hello[60];
  char byebye[60];
#ifdef GCWINNT
  USHORT flags;
  UCHAR logon_chan;
  ULONG watch[8];
  USHORT last_date;
  USHORT last_time;
#else
  unsigned flags;
  unsigned char logon_chan;
  unsigned long watch[8];
  unsigned last_date;
  unsigned last_time;
#endif
  char summary[256];
#ifdef GCWINNT
  UCHAR colors[20];
  SHORT last_read[NBOARDS];
#else
  unsigned char colors[20];
  int last_read[NBOARDS];
#endif
  char enter[10];
  char prompt[30];
  struct stats stats;
  char spare[147];
  char slot[4001];
#ifdef GCWINNT
/* þþþþþþþþþþþþ not stored þþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþ */
#else
                               /* not stored                               */
#endif
  char pad[30];
  char plain[30];
#ifdef GCWINNT
  SHORT line;
#else
  int line;
#endif
  char level;                  /* 0 new user, 1 member, 2 sysop            */
#ifdef GCWINNT
  SHORT board;
  SHORT chan;
  SHORT msgnum;
  SHORT last_private;
  USHORT seconds;
  SHORT chat_request;
  SHORT chat_with;
  ULONG squelch[8];
  ULONG nuke[8];
  UCHAR lines;
  UCHAR color;
  UCHAR color_pos[21];
  UCHAR ncolors;
  UCHAR spare2;
  LONG list_pos;
  SHORT del_msg;
  UCHAR del_board;
#else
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
#endif
  char editing[10];
  char answers[250];           /* also the AFK message and edited User-ID  */
  char text[8192];
};

struct channel_rec {
  char name[9];
  char topic[41];
  char key[16];
#ifdef GCWINNT
  SHORT moderator;
  ULONG invited[8];
#else
  int moderator;
  unsigned long invited[8];
#endif
};

struct board_rec {
  char name[9];
  char topic[41];
  char key[16];
#ifdef GCWINNT
  SHORT last;
  SHORT spare;
#else
  int last;
  int spare;
#endif
  char moderator[30];
#ifdef GCWINNT
  SHORT max;
#else
  int max;
#endif
};

struct msg_rec {               /* DIALBB.DAT                               */
  char key[5];
#ifdef GCWINNT
  char userid[33];
#else
  char userid[32];
#endif
  char handle[256];
#ifdef GCWINNT
  USHORT date;
  USHORT time;
#else
  unsigned date;
  unsigned time;
#endif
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
#ifdef GCWINNT
  USHORT time;
  USHORT date;
#else
  unsigned time;
  unsigned date;
#endif
};

#ifdef GCWINNT
/* þþþþþþþþþþþþ colors, see ansi[] þþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþ */
#else
                               /* colors, see ansi[]                       */
#endif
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
#ifdef GCWINNT
#define INVIS(n) ((usroff(n)->flags & INVISB) ? 1 : 0)
#else
#define INVIS(n) ((user[n].flags & INVISB) ? 1 : 0)
#endif
#define setflag(on, word, flag) ((on) ? ((word) |= (flag)) : ((word) &= ~(flag)))
#ifdef GCWINNT
#define ISNUM(c) isdigit((UCHAR)(c))
#else
#define ISNUM(c) isdigit((unsigned char)(c))
#endif

#ifndef GCWINNT
extern BTVFILE *dfaBB;
#endif
extern char *phrases;
extern struct config_rec config;
extern struct channel_rec *channels;

int check_code(char *answer);                       /* ACTIVATE.C */
char *translate(int unum, char *text);              /* DIALXLT.C */
#ifdef GCWINNT
void logit(char *text, LONG number);
#endif
