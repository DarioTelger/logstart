#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define TXT_NAME "/startedprogs.txt"

char *getpath() { 
  //get path for log.txt
  char *home = getenv("HOME");
  char *logstart = TXT_NAME;
  char *path = malloc(strlen(home) + strlen(logstart) + 1);
  if (path == NULL) {
    printf("path malloc didn't work");
    return NULL;
  }

  strcpy(path, home);
  strcat(path, logstart);

  return path;
}

char *calcTime() {  
 //get formated time
  time_t now = time(NULL);
  struct tm *t = localtime(&now);
  char *mytime = (char *)malloc(100 * sizeof(char));
  if (mytime == NULL) {
    printf("mytime malloc didn't work");
    return NULL;
  }

  strftime(mytime, 100, "%d.%m.%Y %H:%M:%S", t);

  return mytime;
}

char *getArgv(int argc, char *argv[]) { 
  //get argv as a string
  int argvLength = 0;
  
  for (int i = 1; i < argc; i++) {
    argvLength += strlen(argv[i]) + 1;
  }

  char *argvString = malloc(argvLength * sizeof(char));
  if (argvString == NULL) {
    printf("argvString malloc didn't work!");
    return NULL;
  }

  argvString[0] = '\0';
  for (int i = 1; i < argc; i++) {
    strcat(argvString, argv[i]);
    if (i < argc - 1) {
      strcat(argvString, " ");
    }
  }

  return argvString;
}

char *getStrPid() {  
  //getpid and turn it into a string
  int pid = getpid();
  char *mypid = malloc(12 * sizeof(char));
  if (mypid == NULL) {
    printf("mypid malloc didn't work");
    return NULL;
  }   
  sprintf(mypid, "%d", pid);

  return mypid;
}

int main(int argc, char* argv[]) {

  if (argc < 2) {
        printf("Usage: %s <program_to_run> [arguments...]\n", argv[0]);
        return EXIT_FAILURE;
  }

  char *path = getpath();
  if (path == NULL) {
    printf("failed passing path pointer");
    return EXIT_FAILURE;
  }

  char *mytime = calcTime();
  if (mytime == NULL) {
    printf("failed passing mytime pointer");
    return EXIT_FAILURE;
  }

  char *argvString = getArgv(argc, argv);
  if (argvString == NULL) {
    printf("failed passing argvString pointer");
    return EXIT_FAILURE;
  }

  char *mypid = getStrPid();     
  if (mypid == NULL) {
    printf("failed passing mypid pointer");
    return EXIT_FAILURE;
  }

  FILE *fptr;

  fptr = fopen(path, "a+"); //a+ = append and read
  if (fptr == NULL) {
    printf("File couldn't be created/appended");
    return EXIT_FAILURE;
  }

  fprintf(fptr, "%s %s %s\n", mytime, mypid, argvString);  

  fclose(fptr);
  free(argvString);
  free(path);
  free(mytime);
  free(mypid);
  
  execvp(argv[1], &argv[1]); //start given programm, with all arguments. (char *)NULL can be ommited, since c standart guarantees array ending with NULL
  printf("Programm couldn't be executed/doesn't exist");
  
  return EXIT_FAILURE; 
}
