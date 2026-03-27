#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

#include "joblist.h"
#include "try.h"

#define PROMPT "$ "

static char *readCmdLine(void) {
  fprintf(stderr, "%s", PROMPT);
  char *result = NULL;
  size_t len = 0;
  if (getline(&result, &len, stdin) == -1) {
    fprintf(stderr, "\n");
    free(result);
    result = NULL;
  }
  else {
    len = strlen(result);
    if (len > 0 && result[len - 1] == '\n') {
      result[len - 1] = '\0';
    }
  }
  return result;
}

int main(void) {
  char* argv[] = {NULL};
  pid_t n;
  while (true) {
    char *line = readCmdLine();
    if (!line) {
      break;
    }
    Job *job = newJobFromCmdLine(line);
    if (job) {
    	try(n = fork());
    	switch(n){
    		case 0:
    			// execvp(job->cmdLine,argv)
    				// si exec OK tous ce qui est après ne seras jamais executer 
    				//  si exec erreur alors ce qui est dérière sera executer 
    			// try(execvp(job->cmdLine,argv));
    				// si exec ok comme avant
    				// sinon try recupère l'erreur et l'affiche via errno et fait un exit(-1)  
    			try(execvp(job->cmdLine,argv));
    			//exit(-1);
    		default:
    			int wstatus;
    			try(wait(&wstatus));
    	}

      
      //printJob(job);
      delJob(job);
    }
  }
  exit(EXIT_SUCCESS);
}
