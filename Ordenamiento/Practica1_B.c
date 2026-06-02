#include <stdio.h>
#include <stdlib.h>

struct nodo *ini = NULL;
struct nodo *fin = NULL;
int tama;
int opc;

struct nodo {
   int dato;
   struct nodo *sig;
};

void menu(){
   system("clear");
   printf("1->Inserta Ordenado\n");
   printf("2->Despliega\n");
   printf("3->Consulta\n");
   printf("4->Elimina\n");
   printf("5->Busqueda\n");
   printf("6->Busqueda Recursiva\n");
   printf("7->Haz nula\n");
   printf("8->Haz nula recursivo\n");
   printf("9->Salir del programa\n");
   scanf( "%d", &opc);
}



void despliega() {

   struct nodo *ptr = ini;

   printf("\n[ini] =>");
   while(ptr != NULL) {        
      printf(" %d =>",ptr->dato);
      ptr = ptr->sig;
   }

   printf(" [null]\n");
}

void buscar(){

   struct nodo *ptr = ini;
   int nodobuscado = 0;
   int estado = 0;
   int contador = 0;

   printf("Ingresa el elemento que quieres buscar\n");
   scanf("%d",&nodobuscado);
   while((ptr != NULL) && (estado == 0)) {
   	if (ptr -> dato == nodobuscado)
   	        {
   	        	printf("El elemento%d se encuentra en la posicion %d\n",ptr->dato, contador);
   	        	estado =1;
   	        }
   	        else {
   	        	contador++;
   	        }        

      ptr = ptr->sig;
   }
   if (estado == 0)
   {
   	printf("El elemento no fue encontrado\n");
   }
}

int contarelementos(){
	struct nodo *ptr = ini;
	tama = 0;
	while (ptr != NULL){
		tama++;
		ptr = ptr->sig;
	}
	return tama;
}


void consulta(){
	struct nodo *ptr = ini;
	int pos = 0;
	tama = contarelementos();
	printf("Ingresa la posicion que quieres consultar\n");
	scanf("%d",&pos);
	if ((pos>tama) || (pos< 0))
	{
		printf("Ingresaste una posicion inconrrecta\n");
	} else {
		for (int i = 0; i < pos; i++)
		{
			ptr = ptr->sig;
	}
		printf("El valor de la posicion %d es %d\n",pos,ptr-> dato);
	}
}
/*
 void haznull(){
   struct nodo *ptr = ini;
   if(ptr != NULL){
      struct nodo *temp;
      temp = ptr;
      while((temp->sig)->sig != NULL){}{
         temp = ptr->sig;
      }
      free(temp->sig);
      tmp->sig = NULL
   }else{
      printf("No hay elementos para borrar\n");
   }

 }

void insert(int dato) {
   struct nodo *nuevo = (struct nodo*) malloc(sizeof(struct nodo));
   struct nodo *ptr = ini;

   if (ptr == NULL)
   {  
         printf("Entro en v\n");
   		nuevo->dato = dato;
   		nuevo->sig = ini;
   		ini = nuevo;
   } else {
      printf("Entro en false\n");
   	while((ptr != NULL) && (ptr -> dato < dato)){
   		ptr = ptr -> sig;
         printf("Entro en while\n");
   	}
   	   nuevo->dato = dato;
   		nuevo->sig = ptr;
   		ptr = nuevo;
   }
}
*/

void inserta(int dato) {
   struct nodo *link = (struct nodo*) malloc(sizeof(struct nodo));
   link->dato = dato;
   link->sig = ini;
   ini = link;
}

void finalizar() {
   while (getchar() != 's'){
      printf("Pulsa 's' para regresar al menu\n");
   }
}

int main() {
   do
   {
    menu();
    switch(opc) {
      case 1 :
         system("clear");
         printf("Ingresa el valor que quieres agregar\n");
         int val;
         scanf( "%d", &val);
         inserta(val);
         finalizar();
         break;
         case 2 :
         system("clear");
         despliega();
         finalizar();
         break;
         case 3 :
         system("clear");
         consulta();
         finalizar();
         break;
         case 4 :
         system("clear");
         finalizar();
         break;
         case 5 :
            system("clear");
            buscar();
            finalizar();
         break;
         case 6 :
         system("clear");
         finalizar();
         break;
         case 7 :
         system("clear");
         finalizar();
         break;
         case 8 :
         system("clear");
         finalizar();
         break;
         case 9:
            printf("Hasta luego :) \n");
         exit(0);
         break;
      default :
            printf("Opcion no valida\n");
}
   } while (opc != 9);
   return 0;
}