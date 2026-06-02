#include <stdio.h>
#include <stdlib.h>
#include <time.h>

	int opc;
	int size;
	int *A;
	double secs;
	clock_t t_ini, t_fin;

//  METODOS COMUNES
void Menu  (){
	system("clear");
	printf("Elige una de las siguientes opciones\n");
	printf("1.Ordenar Arreglo por el metodo Burbuja\n");
	printf("2.Ordenar Arreglo por el metodo Insercion directa\n");
	printf("3.Ordenar Arreglo por el metodo Seleccion directa\n");
	printf("4.Ordenar Arreglo por el metodo MergeSort Recursivo\n");
	printf("5.Comprar el tiempo de ejecion de los metodos de ordenamiento\n");
	printf("6.Salir\n\n");
	scanf( "%d", &opc);
}

void desplegar() {
	printf("Quieres desplegarlo? 1->Si  2->No\n");
	scanf("%d",&opc);
	if (opc == 1) {
		printf("[");
  		for (int i = 0; i < size; i++) {
    		printf("%d,",A[i]);
  		}
  	}
	printf("]\n");
}

int * inicializar(){
	srand(time(NULL));
	A = (int *) calloc (size,sizeof(int));
    for (int i = 0; i < size; i++) {
    	A[i]=rand()%10;
  	}
  	return A;
}

void finalizar() {
	while (getchar() != 's'){
		printf("Pulsa 's' para regresar al menu\n");
	}
}

// ORDENAMIENTO BURBUJA
void burbuja() {
	int aux;
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size-1; j++) {
			if ( A[j+1] < A[j] ) {
				aux = A[j];
				A[j]=A[j+1];
				A[j+1]=aux;
			}
		}
	}
}

// ORDENAMIENTO INSERCION DIRECTA
void insercion() {
	int pos;
	int aux;
	for (int i = 0; i < size; i++) {
		pos = i;
		aux = A[i];
		while ((pos > 0) && (aux < A[pos-1])) {
			A[pos]=A[pos-1];
			pos--;
		}
		A[pos]= aux;
	}
}

//ORDENAMIENTO SELECCION DIRECTA

int buscamin(int ini, int fin){
	int min;
	int pos_min;
	if (ini < fin){
		min = A[ini];
		pos_min = ini;
		for (int i = ini; i < fin ; i++)
		{
			if (A[i] < min)
			{
				min = A[i];
				pos_min = i;
			}
		}
	}
	return(pos_min);
}

void seleccion(){
	int aux;
	int j;
	for (int i = 0; i < size; i++)
	{
		j = buscamin(i,size);
		aux= A[i];
		A[i]=A[j];
		A[j]= aux;
	}
}

//merge_sort
void intercambia(int ini, int mid, int fin){
  int i, j, k, temp[size];
 
    i = ini;
    k = ini;
    j = mid + 1;
    while ((i <= mid) && (j <= fin))
    {
        if (A[i] <= A[j])
        {
            temp[k] = A[i];
            i++;
        }
        else
        {
            temp[k] = A[j];
            j++;
        }
        k++;
    }
    if (i > mid)
    {
        for (int h = j; h <= fin; h++)
        {
            temp[k] = A[h];
            k++;
        }
    }
    else
    {
        for (int h = i; h <= mid; h++)
        {
             temp[k] = A[h];
             k++;
        }
    }
 
    for (int h = ini; h <= fin; h++)
    {
        A[h] = temp[h];
    }
}
void mergesort(int ini, int fin){
      int mid;
 
    if(ini < fin)
    {
        mid = (ini + fin) / 2;
        mergesort(ini, mid);
        mergesort(mid + 1, fin);
        intercambia(ini, mid, fin);
    }
}

void comprar(){
	// Burbuja
	printf("Cual es el tamaño del Arreglo\n");
	scanf("%d",&size);
	inicializar();
	t_ini = clock();
	burbuja();
	t_fin = clock();
	secs = (double)(t_fin - t_ini) / CLOCKS_PER_SEC;
  	printf("El tiempo que tardo en ordenarse por burbuja es de %.16g milisegundos\n", secs * 1000.0);
	//Seleccion
	inicializar();
	t_ini = clock();
	seleccion();
	secs = (double)(t_fin - t_ini) / CLOCKS_PER_SEC;
  	printf("El tiempo que tardo en ordenarse por seleccion es de %.16g milisegundos\n", secs * 1000.0);
	t_fin = clock();
	//Insercion
	inicializar();
	t_ini = clock();
	insercion();
	t_fin = clock();
	secs = (double)(t_fin - t_ini) / CLOCKS_PER_SEC;
  	printf("El tiempo que tardo en ordenarse por insercion es de %.16g milisegundos\n", secs * 1000.0);
	//mergesort
	inicializar();
	t_ini = clock();
    mergesort(0,size);
    t_fin = clock();
    secs = (double)(t_fin - t_ini) / CLOCKS_PER_SEC;
  	printf("El tiempo que tardo en ordenarse por mergesort es de %.16g milisegundos\n", secs * 1000.0);

}
int main(int args, char *argv[] ){
	do {
	Menu();
	switch(opc) {
		case 1 :
			system("clear");
			printf("*************************\nORDENAMIENTO POR BURBUJA\n*************************\n");
			printf("Cual es el tamaño del Arreglo\n");
			scanf("%d",&size);
			inicializar();
			printf("El arreglo ah sido creado. ");
			desplegar();
			t_ini = clock();
      		burbuja();
      		t_fin = clock();
      		printf("El arreglo a sido ordenado. ");
      		desplegar();
			secs = (double)(t_fin - t_ini) / CLOCKS_PER_SEC;
  			printf("El tiempo que tardo en ordenarse es de %.16g milisegundos\n", secs * 1000.0);
			finalizar();
      	break;
      	case 2 :
      		system("clear");
      		printf("*************************\nORDENAMIENTO POR INSERCION DIRECTA\n*************************\n");
			printf("Cual es el tamaño del Arreglo\n");
			scanf("%d",&size);
			inicializar();
			printf("El arreglo ah sido creado. ");
			desplegar();
			t_ini = clock();
			insercion();
      		t_fin = clock();
      		printf("El arreglo a sido ordenado. ");
      		desplegar();
			secs = (double)(t_fin - t_ini) / CLOCKS_PER_SEC;
  			printf("El tiempo que tardo en ordenarse es de %.16g milisegundos\n", secs * 1000.0);
			finalizar();
      	break;
      	case 3 :
      		system("clear");
      		printf("*************************\nORDENAMIENTO POR SELECCION DIRECTA\n*************************\n");
			printf("Cual es el tamaño del Arreglo\n");
			scanf("%d",&size);
			inicializar();
			printf("El arreglo ah sido creado. ");
			desplegar();
			t_ini = clock();
			seleccion();
      		t_fin = clock();
      		printf("El arreglo a sido ordenado. ");
      		desplegar();
			secs = (double)(t_fin - t_ini) / CLOCKS_PER_SEC;
  			printf("El tiempo que tardo en ordenarse es de %.16g milisegundos\n", secs * 1000.0);
			finalizar();
      	break;
      	case 4 :
      		system("clear");
      		printf("*************************\nORDENAMIENTO POR  MergeSort\n*************************\n");
      		printf("Cual es el tamaño del Arreglo\n");
			scanf("%d",&size);
      		inicializar();
			printf("El arreglo ah sido creado. ");
			desplegar();
      		t_ini = clock();
      		mergesort(0,size);
      		t_fin = clock();
      		printf("El arreglo a sido ordenado. ");
      		desplegar();
			secs = (double)(t_fin - t_ini) / CLOCKS_PER_SEC;
  			printf("El tiempo que tardo en ordenarse es de %.16g milisegundos\n", secs * 1000.0);
			finalizar();
      	break;
      	case 5 :
      		system("clear");
      		comprar();
      		finalizar();
      	break;
      	case 6:
      		printf("Hasta luego :) \n");
			exit(0);
			break;
		default :
   			printf("Opcion no valida\n");
}
	}while (opc!=6);
	return 0;
}