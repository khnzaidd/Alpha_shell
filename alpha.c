#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#define MAX_HISTORY 100
int main(int argc, char** argv){
	system("clear");
	char* sa[50];
	char indata[100];
	char current_path[150];
	char history[MAX_HISTORY][200];
	int history_count=0;
	while(1){
		getcwd(current_path,sizeof(current_path));
		char* home=getenv("HOME");
		if(strncmp(current_path,home,strlen(home))==0){
			printf("~%s alpha> ",current_path+strlen(home));
		}else{
			printf("%s alpha>",current_path);
		}
		fgets(indata,sizeof(indata),stdin);
		indata[strcspn(indata,"\n")]=0;
		//scanf(" %[^\n]",indata);
	//	getchar();
		//printf("%s\n",indata);
		//if(strcmp(indata,"exit")==0) return 0;
		if(strlen(indata)==0) continue;
		strcpy(history[history_count % MAX_HISTORY],indata);
		history_count++;
		if(strcmp(indata,"exit")==0) return 0;
		int i=0;
		char *a=strtok(indata," ");
		while (a !=NULL && i<49){
			sa[i++]=a;
			a=strtok(NULL, " ");
		}
		sa[i]=NULL;
		if(strcmp(sa[0],"history")==0){
			int k;
			for(k=0;k<history_count && k<MAX_HISTORY;k++){
				printf("%d %s\n",k+1,history[k]);
			}
			continue;
		}
		if (strcmp(sa[0], "cd")==0){
			//char path[300];
			if (sa[1]==NULL){
				chdir(getenv("HOME"));
			}else if(strcmp(sa[1],"~")==0){
				chdir(getenv("HOME"));
			}else{
				 if(chdir(sa[1])!=0){
					printf("cd failed\n");
				}
			}
			continue;
		}
		int background=0;
		int j;
		for(j=0;sa[j]!=NULL;j++){
			if(strcmp(sa[j],"&")==0){
				background=1;
				sa[j]=NULL;
				break;
			}
		}
		pid_t pid=fork();
		if(pid<0){
			printf("fork not called\n");
		}
//		for (int j=0; sa[j]!=NULL; j++){
//			printf("%s\n",sa[j]);
//		}
		//if (pid<0){
		//	printf("fork not called\n");
		if(pid==0){
			execvp(sa[0],sa);
			//printf("child created\n");
			perror("exec failed");
			exit(1);
		}else{
		//	printf("parent waiting\n");
			if(!background){
				wait(NULL);
			}
		//	printf("finished waiting\n");
		}
	}
	return 0;
}
