/****************************************************************************/
/*     File: DIALXLT.C                                                      */
/*  Purpose: DialChat - the phrases of DIALCHAT.XLT                         */
/****************************************************************************/

#ifdef GCWINNT
#include "gcomm.h"
#include "gme.h"
#include "majorbbs.h"
#include "fsdbbs.h"
#include "dialmsg.h"
#endif
#include "dialchat.h"

static void replace(char *phrase, char *with1, char *with2);

char *translate(int unum, char *text)
{
  char phrase[20];
  char with1[25];
  char with2[25];
  int i;

  if (sameas(channels[VDA(unum)->chan].name, "ebonix")) {
    sprintf(vdatmp, " %s ", strlwr(text));
    for (i = 0; i < NXLATS && phrases[i * XLATSIZ]; i++) {
      if (sscanf(&phrases[i * XLATSIZ], "%[^|]|%[^|]|%[^|]|", phrase, with1, with2)) replace(phrase, with1, with2);
    }
    return vdatmp + 1;
  }
  return text;
}

static void replace(char *phrase, char *with1, char *with2)
{
  char *at;
  char *next;
  char *from;

  for (from = vdatmp; (at = strstr(from, phrase)) != NULL; from = next - 1) {
    next = at + strlen(phrase);
    strcpy(vdatmp + 2000, next);
    if (*with2 && random(2)) {
      strcpy(at, with2);
      next = at + strlen(with2);
    }
    else {
      strcpy(at, with1);
      next = at + strlen(with1);
    }
    strcat(at, vdatmp + 2000);
  }
}
#ifdef GCWINNT

void logit(char *text, LONG number)
{
  FILE *fp;

  fp = fopen("dial.log", "a+");
  if (fp != NULL) {
    fprintf(fp, "%s %ld\n", text, number);
    if (fp != NULL) fclose(fp);
  }
}
#endif
