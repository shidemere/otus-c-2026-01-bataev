#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "encoding.h"

int main(int argc, char *argv[]) {
  if (argc != 4) {
    fprintf(stderr, "application start failed: need to specify {input file, encoding, output file}\n");
    return 1;
  }


  // TODO replace with arguments parsing
  FILE *in = fopen(argv[1], "r");
  if (in == NULL) {
    fprintf(stderr, "can't open input file\n");
    return 1;
  }
  FILE *out = fopen(argv[3], "a+"); // r+ -> file must be existing, read and write
  if (out == NULL) {
    fprintf(stderr, "can't open output file\n");
    return 1;
  }
  enum Encoding encoding = define_input_encoding(argv[2]);

  if (encoding == UNKNOW) {
    fprintf(stderr, "convertation failed: unknown encoding\n" );
    fprintf(stderr, "available encoding: CP-1251, KOI8-R, ISO-8859-5\n" );
    return 1;
  }
  write_from_to_with_encoding(in, out, encoding); 
  return 0;
}

enum Encoding define_input_encoding(char *str) {
  enum Encoding result = UNKNOW;
  if (strstr(str, "CP-1251") != NULL) result = CP_1251;
  if (strstr(str, "KOI8-R") != NULL) result = KOI8_R;
  if (strstr(str, "ISO-8859-5") != NULL) result = ISO_8859_5;

  return result;
}


void write_from_to_with_encoding(FILE* from, FILE* to, enum Encoding encoding) {
  int ch;
  if (encoding == 1) {
    while ((ch = fgetc(from)) != EOF) {
     char buf[4];
     size_t len = CodepointToUTF8(cp1251_to_unicode[(unsigned char) ch], buf);
     for (size_t j = 0; j < len; j++) {
       fputc(buf[j], to);
     }
    }
    return;
  }
  if (encoding == 2) {
    while ((ch = fgetc(from)) != EOF) {
     char buf[4];
     size_t len = CodepointToUTF8(koi8r_to_unicode[(unsigned char) ch], buf);
     for (size_t j = 0; j < len; j++) {
       fputc(buf[j], to);
     }
    }
    return;
  }
  if (encoding == 3) {
    while ((ch = fgetc(from)) != EOF) {
     char buf[4];
     size_t len = CodepointToUTF8(iso8859_5_to_unicode[(unsigned char) ch], buf);
     for (size_t j = 0; j < len; j++) {
       fputc(buf[j], to);
     }
    }
    return;
  }
}

size_t CodepointToUTF8(uint32_t codepoint, char buf[4]) {
    if (codepoint <= 0x7F) {
        buf[0] = (char)codepoint;
        return 1;
    } else if (codepoint <= 0x7FF) {
        buf[0] = (char)(0xC0 | ((codepoint >> 6) & 0x1F));
        buf[1] = (char)(0x80 | (codepoint & 0x3F));
        return 2;
    } else if (codepoint <= 0xFFFF) {
        buf[0] = (char)(0xE0 | ((codepoint >> 12) & 0x0F));
        buf[1] = (char)(0x80 | ((codepoint >> 6) & 0x3F));
        buf[2] = (char)(0x80 | (codepoint & 0x3F));
        return 3;
    } else if (codepoint <= 0x10FFFF) {
        buf[0] = (char)(0xF0 | ((codepoint >> 18) & 0x07));
        buf[1] = (char)(0x80 | ((codepoint >> 12) & 0x3F));
        buf[2] = (char)(0x80 | ((codepoint >> 6) & 0x3F));
        buf[3] = (char)(0x80 | (codepoint & 0x3F));
        return 4;
    }
    return 0; // некорректный код
}
