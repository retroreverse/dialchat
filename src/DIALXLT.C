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

/* Apply the channel's configured text substitutions when enabled. */
char *translate(int unum, char *text)
{
  char phrase[20]; /* Source phrase parsed from one translation record. */
  char with1[25]; /* Primary replacement from the translation record. */
  char with2[25]; /* Optional alternate replacement. */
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

/* Replace matching phrases in the work buffer, preserving the following text. */
static void replace(char *phrase, char *with1, char *with2)
{
  char *at; /* Start of the current match in the work buffer. */
  char *next; /* Position immediately after the match or replacement. */
  char *from; /* Position where the next search starts. */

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
/* Append a text-and-number entry to the DialChat log. */
#ifdef GCWINNT

void logit(char *text, LONG number)
{
  FILE *fp; /* Handle for the append-only log file. */

  fp = fopen("dial.log", "a+");
  if (fp != NULL) {
    fprintf(fp, "%s %ld\n", text, number);
    if (fp != NULL) fclose(fp);
  }
}
#endif
