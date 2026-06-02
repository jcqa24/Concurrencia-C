#include <stdio.h>
#include <stdlib.h>

#define MAX 11
struct cola_sillas{
	int frente;
	int posterior;
	int A[MAX];
	int valor;
	
};
typedef struct cola_sillas Cola_sillas;
Cola_sillas c_s;
//c.posterior=0;
//c.frente=0;


void Encolar_sillas(int elem){
	if(((c_s.posterior +1)%MAX) == c_s.frente){
		printf("La cola esta llena\n");
	}else{
		c_s.A[c_s.posterior] = elem;
		c_s.posterior = (c_s.posterior +1)%MAX;
	}
}

int Desencolar_sillas(){
	if (c_s.frente ==c_s.posterior){
		printf("La cola esta vacia");
		return -1;
	}else{
		int aux= c_s.A[c_s.frente];
		c_s.frente=(c_s.frente+1) % MAX;
		return aux; 
	}
}

void hazNula_sillas(){
	if (c_s.frente ==c_s.posterior){
		printf("La cola esta vapia");
	}else{
		c_s.frente = 0;
		c_s.posterior=0; 
	}
}

void imprime_sillas(){
	int i;
	for(i = c_s.frente; i< c_s.posterior; i++){
		printf("%d ", c_s.A[i]);
	}
	printf("\n"); 
}

int esVacia_sillas(){
	if(c_s.frente == c_s.posterior){
		return 1;
	}else{
		return 0;
	}
}


/*int main(){
	c.frente = 0;
	c.posterior=0;
	Encolar(4);
	Encolar(5);
	Encolar(7);
	imprime();
	Desencolar();
	imprime();
	return 0;
}*/
