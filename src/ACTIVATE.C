/* Is this the activation code of this system's serial number? */

int check_code(char *answer)
{
  char code[8];

#ifdef GCWINNT
  code[0] = bturno[1] + bturno[3] - 38;
  code[2] = bturno[0] + bturno[5] - 40;
  code[4] = bturno[6] + bturno[4] - 32;
  code[6] = bturno[2] + bturno[2] - 30;
  code[5] = bturno[7] + bturno[2] - 36;
  code[1] = bturno[1] + code[0] - 31;
  code[3] = bturno[3] + code[2] - 34;
#else
  code[0] = bturno[1] + bturno[3] - 40;
  code[2] = bturno[0] + bturno[5] - 38;
  code[4] = bturno[6] + bturno[4] - 36;
  code[6] = bturno[2] + bturno[2] - 34;
  code[5] = bturno[7] + bturno[2] - 32;
  code[1] = bturno[1] + code[0] - 30;
  code[3] = bturno[3] + code[2] - 31;
#endif
  code[7] = '\0';
  return sameas(code, answer);
}
