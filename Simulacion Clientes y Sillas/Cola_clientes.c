#include <stdio.h>
#include <stdlib.h>

#define MAX2 21
struct cola_clientes{
	int frente;
	int posterior;
	int A[MAX];
	int valor;
	
};
typedef struct cola_clientes Cola_clientes;
Cola_clientes c_c;
//c_c.posterior=0;
//c_c.frente=0;


void Encolar_cliente(int elem){
	if(((c_c.posterior +1)%MAX) == c_c.frente){
		printf("La cola esta llena\n");
	}else{
		c_c.A[c_c.posterior] = elem;
		c_c.posterior = (c_c.posterior +1)%MAX;
	}
}

int Desencolar_cliente(){
	if (c_c.frente ==c_c.posterior){
		printf("La cola esta vacia");
		return -1;
	}else{
		int aux= c_c.A[c_c.frente];
		c_c.frente=(c_c.frente+1) % MAX;
		return aux; 
	}
}

void hazNula_cliente(){
	if (c_c.frente ==c_c.posterior){
		printf("La cola de clientes esta vacia");
	}else{
		c_c.frente = 0;
		c_c.posterior=0; 
	}
}

void imprime_cliente(){
	int i;
	for(i = c_c.frente; i< c_c.posterior; i++){
		printf("%d ", c_c.A[i]);
	} 
}

int esVacia_cliente(){
	if(c_c.frente == c_c.posterior){
		return 1;
	}else{
		return 0;
	}
}

int frente_cliente(){
	return c_c.A[c_c.frente];
}

/*int main(){
	c_c.frente = 0;
	c_c.posterior=0;
	Encolar(4);
	Encolar(5);
	Encolar(7);
	imprime();
	Desencolar();
	imprime();
	return 0;
}*/
