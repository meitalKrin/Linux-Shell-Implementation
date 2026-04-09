#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main (){

char UserInput[500];
char*arg[26];
pid_t id;
while(1){


printf("enter your command/ write leave to exit:");

if (fgets(UserInput,sizeof(UserInput),stdin) == NULL){
printf("INPUT ERROR");
break;
}
//delete enter  part from string
UserInput[strcspn(UserInput,"\n")] =0;
if(strstr(UserInput , "leave") !=NULL){
printf("leave request  detected");
break;
}


int  i=0;
//brake to diff  words
char *tok = strtok(UserInput," ");
while(tok != NULL && i <25){
arg[i] = tok;
tok = strtok(NULL," ");
i++;
}
//execv will know to sstop
arg[i]=NULL;
//seperat to  son and father
id=fork();


if(id<0){
perror("fork error");
}
else if(id == 0){
execv(arg[0],arg);
//get path
char *path_evn = getenv("PATH");
char *path_copy= strdup(path_evn);
char *dir = strtok(path_copy,":");

while(dir != NULL){
char full_path[1024];
sprintf(full_path,"%s/%s",dir,arg[0]);
execv(full_path , arg);
dir= strtok(NULL,":");

}
perror("execution error , comment not found");
exit(1);

}else{
wait(NULL);}

}
return 0;

}