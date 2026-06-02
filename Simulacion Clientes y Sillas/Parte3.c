#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#include <time.h>
#include "Cola_sillas.c"
#include "Cola_clientes.c"
#include <sys/time.h>

#define MAX_SILLAS 10
#define MAX_BANCO 20
#define MAX_CLIENTES 30 
#define MAX_CAJEROS  5

struct cliente{
	long tid;
};
typedef struct cliente Cliente;

struct cajero{
	long tid;
	int cont;
};
typedef struct cajero Cajero;


pthread_mutex_t candado = PTHREAD_MUTEX_INITIALIZER;

//pthread_mutex_t cajero = PTHREAD_MUTEX_INITIALIZER;

int A_sillas[MAX_SILLAS];

sem_t entrada; // semafoto para simular la fila a la entrada del banco
sem_t sillas; // semaforo para simular las sillas del banco
sem_t turno;//semaforo para entrar a la cola de espera
sem_t clientes;//semaforo que indca si hay clientes en espera
sem_t lugar;
sem_t turno_sillas;
int num_clientes = MAX_CLIENTES;

void sienta(int cli){
	int i;
	for(i = 0; i<MAX_SILLAS;i++){
		if(A_sillas[i] == 0){
			A_sillas[i] = cli;
			break;
		}
	}
}

void quita(int cli){
	int i;
	for(i = 0; i<MAX_SILLAS;i++){
		if(A_sillas[i] == cli){
			A_sillas[i] = 0;
			break;
		}
	}
}

void muestra(){
	int i;
	for(i=0; i<MAX_SILLAS; i++){
			printf("%d", A_sillas[i]);
		
		
	}
	printf("\n");
}

int pos(int bus){
	int i;
	for(i = 0; i < MAX_SILLAS; i++){ 
		if(bus == A_sillas[i]){
			return i+1;
		}
	}
	return -1 ;
}

void * cliente(void* args){
	sleep(rand()%10);//duerme la llegada de los clientes
	Cliente *c = (Cliente*)args;
	sem_wait(&entrada);	
		printf("	Soy el cliente con ID %ld\n",c->tid);
		sem_wait(&sillas);	
			sem_wait(&turno_sillas);
			sienta(c->tid);
			printf("	Soy el cliente %ld y estoy sentado en la silla: %d\n",c->tid,Desencolar_sillas(pos(c->tid)));
			sem_post(&turno_sillas);
		sem_wait(&clientes);
			sem_wait(&turno);
				Encolar_cliente(c->tid);
			sem_post(&turno);
		sem_post(&lugar);
	pthread_exit(NULL);
}

void* cajero(void* args){
	clock_t  ini, fin;
	int cli;
	Cajero *Caj;
	Caj = (Cajero*)args;
	printf("Hola soy el Cajero_%ld\n", Caj->tid);
	while(num_clientes > 0){
		sem_wait(&lugar);
			sem_wait(&turno);
				printf("Cajero_%ld atiendo al cliente: %d\n",Caj->tid ,cli = Desencolar_cliente());
				Caj->cont ++;
				num_clientes --;
			sem_post(&turno);
			ini = clock();
			sleep(rand()%10);
			fin = clock();
			printf("	Soy el cliente %d y tardaron en atenderme: %f minutos\n",cli,((fin - ini)/(double)CLOCKS_PER_SEC)*10000);
			sem_wait(&turno_sillas);
				Encolar_sillas(pos(cli));
				quita(cli);
			sem_post(&turno_sillas);
			sem_post(&sillas);
		sem_post(&clientes);
		sem_post(&entrada);
	}
	pthread_exit(NULL);
}

int main(){
	srand(time(NULL));
	system("clear");
	long i;

	c_s.posterior=0;
	c_s.frente=0;

	c_c.posterior=0;
	c_c.frente=0;

	sem_init(&entrada,0,MAX_BANCO);
	sem_init(&sillas,0,MAX_SILLAS); 
	sem_init(&turno,0,1);
	sem_init(&turno_sillas,0,1);
	sem_init(&lugar,0,0);
	sem_init(&clientes,0,MAX_BANCO);
	
	pthread_t hilos_cajeros[MAX_CAJEROS];
	Cajero **Caj;
	Caj  = (Cajero **) malloc(MAX_CAJEROS * sizeof(Cajero*));

	pthread_t hilos_clientes[MAX_CLIENTES];
	Cliente **C;
	C  = (Cliente **) malloc(MAX_CLIENTES * sizeof(Cliente*));
	
	for(i = 0; i < MAX_SILLAS; i++){
		Encolar_sillas(i+1);
	}

	for(i = 0; i<MAX_CAJEROS;i++){
		Caj[i] = (Cajero *) malloc(sizeof(Cajero));
		Caj[i]->tid = i +1;
		Caj[i]->cont = 0;
		pthread_create(&hilos_cajeros[i],NULL, cajero, (void*)Caj[i]);
	}

	for(i= 0; i< MAX_CLIENTES; i++){
		C[i] = (Cliente *) malloc(sizeof(Cliente));
		C[i]->tid = i +1;
		pthread_create(&hilos_clientes[i],NULL, cliente, (void*)C[i]);
	}
	
	for(i= 0; i< MAX_CLIENTES; i++){ 	
		pthread_join(hilos_clientes[i],NULL);
	}

	for(i= 0; i< MAX_CAJEROS; i++){ 
		pthread_join(hilos_cajeros[i],NULL);	
	}

	for(i= 0; i< MAX_CAJEROS; i++){ 
		printf("Cajero_%ld atendi : %d clientes\n",i+1, Caj[i]->cont);
	}
 	return 0;
}
































