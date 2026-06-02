#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <pwd.h>
#include <string.h>

char str1[100];

void CrearHijos(char *proceso) {
	for(int i=0;i<2;i++){
		struct passwd *p;
		uid_t uid;

if ((p = getpwuid(uid = getuid())) == NULL)
	 perror("getpwuid() error");
	 	if(!fork()){
			printf("%s		%d		%d		%s	%s\n",p->pw_name,getpid(),getppid(),ttyname( 0 ),proceso);
		break;
		}
	}
}




int main(int args, char *argv[] ){

	int pro;
	printf("Ingresa la profundidad \n");
	scanf("%d",&pro );
	printf("UID 		PID 		PPID		TTY 		COMPAC\n" );
	strcpy(str1, argv[0]);

	for(int i=0;i<pro;i++){
		CrearHijos(str1);
	}

	while (1);

return 0;}
