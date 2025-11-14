#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

int
main(int argc, char *argv[])
{
  if(argc < 2){
    fprintf(2, "Usage:sixfive");
    exit(1);
  }
  while(argc-- && argc >= 1){
    int fd = open(argv[argc], O_RDONLY);
    char buf[1024];
    char num_str[20];
    int n;
    while((n = read(fd, buf, sizeof(buf))) > 0){
      int num_idx = 0;
      for(int i = 0;i < n;++i){
        char c = buf[i];
        if(c >= '0' && c <= '9'){
          num_str[num_idx++] = c;
          continue;
        }
        if(strchr("-\r\t\n./,", c) != 0){
          if(num_idx > 0){
            num_str[num_idx] = '\0';
            int num = atoi(num_str);
            if(num % 5 == 0 || num % 6 == 0){
              fprintf(1, "%d\n", num);
            }
            num_idx = 0;
          }
        }
      }
      if(num_idx > 0){
        int num = atoi(num_str);
        if(num % 5 == 0 || num % 6 == 0){
          fprintf(1, "%d\n", num);
        }
      }
    }
    close(fd);
  }
  exit(0);
}