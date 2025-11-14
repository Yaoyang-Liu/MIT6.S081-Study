#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/param.h"

void find_helper(char const *path, char const *target, char **exec_argv, int has_exec){
  char buf[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  if((fd = open(path, O_RDONLY)) < 0){
    fprintf(2, "ls: cannot open %s\n", path);
    exit(1);
  }

  if(fstat(fd, &st) < 0){
    fprintf(2, "ls: cannot stat %s\n", path);
    close(fd);
    exit(1);
  }

  switch(st.type){
    case T_FILE:
      fprintf(2, "Usage:find dir file\n");
      exit(1);

    case T_DIR:
      if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
        printf("ls: path too long\n");
        break;
      }
      strcpy(buf, path);
      p = buf+strlen(buf);
      *p++ = '/';
      while(read(fd, &de, sizeof(de)) == sizeof(de)){
        if(de.inum == 0 || strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0) continue;
        memmove(p, de.name, DIRSIZ);
        p[DIRSIZ] = 0;
        if(stat(buf, &st) < 0){
          printf("ls: cannot stat %s\n", buf);
          continue;
        }
        if(st.type == T_DIR){
          find_helper(buf, target, exec_argv, has_exec);
        } else if(st.type == T_FILE){
          if(strcmp(de.name, target) == 0){
            if(has_exec){
              int pid = fork();
              if(pid == 0){
                char *child_argv[MAXARG];
                int i = 0;
                while (exec_argv[i]) {
                  child_argv[i] = exec_argv[i];
                  i++;
                }
                child_argv[i] = buf;
                child_argv[i+1] = 0;
                exec(exec_argv[0], child_argv);
                fprintf(2, "exec failed");
                exit(1);
              }
              wait(0);
            } else {
              printf("%s\n", buf);
            }
          }
        }
      }
      break;
  }
  close(fd);
}

int main(int argc, char *argv[]){
  if(argc < 3){
    fprintf(2, "Usage:find\n");
    exit(1);
  }
  
  char const *path = argv[1];
  char const *target = argv[2];
  char *exec_argv[MAXARG] = {(void *)0};
  int has_exec = 0;
  if(strcmp(argv[3], "-exec") == 0){
    has_exec = 1;
    for(int i=4;i<argc;++i){
      exec_argv[i-4] = argv[i];
    }
  }
  
  find_helper(path, target, exec_argv, has_exec);
  exit(0);
}