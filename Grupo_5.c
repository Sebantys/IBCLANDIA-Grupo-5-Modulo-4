#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CANT_ESTADOS_ATRACCION 4
#define CANT_TIPOS_ENTRADAS 4


struct Parque{  
    char *nombre; 
    struct NodoZona *raizZonas; 
    struct ListaVisitantes *visitantes;  
    struct DatosParque *datos; 
}; 

struct DatosParque{ 
    int totalEntradas; 
    int capacidadMax; 
    int visitantesActuales; 
    int visitantesTotales; 
    int horaInicio; 
    int horaTermino; 
    int ingresosTotales; 
}; 

struct ListaVisitantes{
    struct NodoVisitante *head; 
    int cantidad;
    struct NodoVisitante *tail; 
};

struct NodoVisitante{ 
    struct Visitante *visitante;  
    struct NodoVisitante *ant, *sig; 
}; 

struct Visitante{  
    int id; 
    int altura; 
    int edad; 
    char *nombre;  
    struct NodoEntrada *entrada; 
    int dentroParque;  
    struct NodoAtracciones *atracciones; 
    int totalAtraccionesVisitadas; 
}; 

struct NodoZona{ 
    struct Zona *zona; 
    struct NodoZona *izq, *der; 
}; 

struct Zona{  
    int id;  
    char *nombre; 
    char *tematica;  
    int horaInicio; 
    int horaTermino; 
    struct ListaAtracciones *atracciones; 
    int capacidadMax; 
}; 

struct ListaAtracciones{ 
    struct NodoAtracciones *head; 
    int cantidad; 
    struct NodoAtracciones *tail; 
}; 

struct NodoAtracciones{ 
    struct Atraccion *atraccion; 
    struct NodoAtracciones *ant, *sig; 
}; 

struct Atraccion{ 
    int codigo; 
    int alturaMin; 
    int edadMin; 
    char *nombre; 
    int capacidadMax; 
    int tiempoCiclo; 
    int tiempoFueraDeServicio; 
    int admiteFastPass; 
    struct Visitante **ocupantes;  
    int totalOcupados; 
    struct ListaEspera *filaEspera;  
    char *estado; 
}; 

struct NodoEntrada{ 
    struct Entrada *entrada;
    struct NodoEntrada *ant,*sig; 
}; 

struct Entrada{ 
    int id; 
    int valor; 
    char *tipo;  
    char *estado; 
}; 

struct NodoFila{
    struct Visitante *visitante; 
    struct NodoFila *ant, *sig; 

}; 

struct ListaEspera{ 
    struct NodoFila *inicio; 
    struct NodoFila *final; 
    int cantidad; 
}; 

/* Prototipos necesarios para evitar conflictos de lectura */
struct Visitante *leerVisitante(struct Parque *parque);
struct Entrada *leerEntrada(struct Parque *parque);
int validarEstadoEntrada(char *estado);
int cambiarEstadoEntrada(struct Visitante *visitante, int idEntrada, char *nuevoEstado);
struct Zona *buscarZonaPorId(struct NodoZona *raiz, int id);

/*===========================================================
* FUNCIONES CREAR
*==========================================================*/

/************************
 * FUNCION: crearNodoFila
 * DESCRIPCION: Crea e inicializa nodos de visitantes esperando en la fila.
 * RETORNO: Retorna un puntero o estructura con el dato solicitado o creado.
 ************************/
struct NodoFila *crearNodoFila(struct Visitante *visitante){
    struct NodoFila *nodoFila = (struct NodoFila *)malloc(sizeof(struct NodoFila));
    nodoFila->visitante = visitante;
    nodoFila->ant = NULL;
    nodoFila->sig = NULL;
    return nodoFila;
}


/************************
 * FUNCION: crearListaEspera
 * DESCRIPCION: Crea e inicializa una lista de visitantes en espera, guardando una
 * referencia al head y tail de la lista que al principio son NULL.
 * RETORNO: Retorna un puntero a la lista.
 ************************/
struct ListaEspera *crearListaEspera(){
    struct ListaEspera *lista = (struct ListaEspera *)malloc(sizeof(struct ListaEspera));

    lista->inicio  = NULL;
    lista->final   = NULL;
    lista->cantidad = 0;

    return lista;
}


/************************
 * FUNCION: crearDatosParque
 * DESCRIPCION: Crea e inicializa un struct con los datos del parque, dejando sus
 *              campos listos para ser utiizados.
 * RETORNO: Retorna un puntero a la estructura DatosParque recien creada.
 ************************/
struct DatosParque *crearDatosParque(int capacidadMax, int horaInicio, int horaTermino){
    struct DatosParque *datos = (struct DatosParque *)malloc(sizeof(struct DatosParque));

    datos->totalEntradas       = 0;
    datos->capacidadMax        = capacidadMax;
    datos->visitantesActuales  = 0;
    datos->visitantesTotales   = 0;
    datos->horaInicio          = horaInicio;
    datos->horaTermino         = horaTermino;
    datos->ingresosTotales     = 0;

    return datos;
}


/************************
 * FUNCION: crearNodoVisitante
 * DESCRIPCION: Crea e inicializa un nodo con la info del visitante.
 * RETORNO: Retorna un puntero al nodo recien creado.
 ************************/
struct NodoVisitante *crearNodoVisitante(struct Visitante *visitante){
    struct NodoVisitante *nodo = (struct NodoVisitante *)malloc(sizeof(struct NodoVisitante));

    nodo->visitante = visitante;
    nodo->ant = NULL;
    nodo->sig = NULL;

    return nodo;
}


/************************
 * FUNCION: crearListaVisitantes
 * DESCRIPCION: Crea e inicializa la lista de los visitantes (doblemente enlazada
 * y con nodo fantasma).
 * RETORNO: Retorna un puntero a estructura recien creada.
 ************************/
struct ListaVisitantes *crearListaVisitantes(){
    struct ListaVisitantes *lista;
    struct NodoVisitante *fantasma;


    lista = (struct ListaVisitantes *)malloc(sizeof(struct ListaVisitantes));
    fantasma = crearNodoVisitante(NULL);

    lista->head = fantasma;
    lista->tail = fantasma;
    lista->cantidad = 0;

    return lista;
}


/************************
 * FUNCION: crearNodoAtracciones
 * DESCRIPCION: Crea e inicializa los nodos con la info de las atracciones.
 * RETORNO: Retorna un puntero al nodoAtraccion recien creado.
 ************************/
struct NodoAtracciones *crearNodoAtracciones(struct Atraccion *atraccion){
    struct NodoAtracciones *nodoAtraccion = (struct NodoAtracciones *)malloc(sizeof(struct NodoAtracciones));
    nodoAtraccion->atraccion = atraccion;
    nodoAtraccion->ant = NULL;
    nodoAtraccion->sig = NULL;
    return nodoAtraccion;
}


/************************
 * FUNCION: crearListaAtracciones
 * DESCRIPCION: Crea e inicializa la lista doblemente enlazada de atracciones con nodo fantasma.
 * RETORNO: Retorna un puntero a la estructura ListaAtracciones recien creada.
 ************************/
struct ListaAtracciones *crearListaAtracciones(){
    struct ListaAtracciones *lista;
    struct NodoAtracciones *fantasma;

    lista = (struct ListaAtracciones *)malloc(sizeof(struct ListaAtracciones));
    fantasma = crearNodoAtracciones(NULL);

    lista->head = fantasma;
    lista->tail = fantasma;
    lista->cantidad = 0;

    return lista;
}


/************************
 * FUNCION: existeIdZona
 * DESCRIPCION: Verifica si existe una zona con el ID indicado en el parque.
 * RETORNO: Retorna 1 si existe, 0 en caso contrario.
 ************************/
int existeIdZona(struct Parque *parque, int id){
    if (parque == NULL){
        return 0;
    }

    if (buscarZonaPorId(parque->raizZonas, id) != NULL){
        return 1;
    }
    return 0;
}


/************************
 * FUNCION: generarIdZona
 * DESCRIPCION: Genera un identificador único para una nueva zona del parque.
 * RETORNO: Retorna el ID generado o -1 si no se pudo.
 ************************/
int generarIdZona(struct Parque *parque){
    int id;
    int intentos;

    if (parque == NULL){
        return -1;
    }

    for (intentos = 0; intentos < 9000; intentos++){
        id = 1000 + rand() % 9000;

        if (!existeIdZona(parque, id)){
            return id;
        }
    }

    return -1;
}

/************************
 * FUNCION: generarCodigoAtraccion
 * DESCRIPCION: Genera un codigo unico que se incrementa en 1 por cada atracción.
 * RETORNO: Retorna el código generado.
 ************************/
int generarCodigoAtraccion(){
    static int codigoAtraccion = 0;
    return ++codigoAtraccion;
}


/************************
 * FUNCION: crearNodoZona
 * DESCRIPCION: Crea e inicializa un nodo de zona en el arbol binario.
 * RETORNO: Retorna un puntero al nodoZona recien creado.
 ************************/
struct NodoZona *crearNodoZona(struct Zona *zona){
    struct NodoZona *nodo = (struct NodoZona *)malloc(sizeof(struct NodoZona));

    nodo->zona = zona;
    nodo->izq = NULL;
    nodo->der = NULL;
    return nodo;
}


/************************
 * FUNCION: crearAtraccion
 * DESCRIPCION: Crea e inicializa una atracción con los parámetros y lista de espera.
 * RETORNO: Retorna un puntero a la estructura Atraccion recien creada.
 ************************/
struct Atraccion *crearAtraccion(int codigo, char *nombre, int alturaMin, int edadMin, int capacidadMax, int tiempoCiclo, int tiempoFueraDeServicio, int admiteFastPass, char *estado){
    struct Atraccion *atraccion;
    int i;
    
    if (nombre == NULL || estado == NULL) return NULL;
    
    atraccion = (struct Atraccion *)malloc(sizeof(struct Atraccion));
    atraccion->codigo = codigo;
    atraccion->nombre = (char*)malloc((strlen(nombre)+1) * sizeof(char));
    strcpy(atraccion->nombre, nombre);
    
    atraccion->alturaMin = alturaMin;
    atraccion->edadMin = edadMin;
    atraccion->capacidadMax = capacidadMax;
    atraccion->tiempoCiclo = tiempoCiclo;
    atraccion->tiempoFueraDeServicio = tiempoFueraDeServicio;
    atraccion->admiteFastPass = admiteFastPass;
    atraccion->ocupantes = (struct Visitante **)malloc(capacidadMax * sizeof(struct Visitante *));
    
    for (i = 0; i < capacidadMax; i++){
        atraccion->ocupantes[i] = NULL; 
    }
    
    atraccion->totalOcupados = 0;
    atraccion->filaEspera = crearListaEspera();
    atraccion->estado = (char*)malloc((strlen(estado)+1) * sizeof(char));
    strcpy(atraccion->estado, estado);
    
    return atraccion;
}

/************************
 * FUNCION: crearZona
 * DESCRIPCION: Crea e inicializa una zona con nombre, tematica, horarios y lista de atracciones.
 * RETORNO: Retorna un puntero a la estructura Zona recien creada.
 ************************/
struct Zona *crearZona(int id, char *nombre, char *tematica, int horaInicio, int horaTermino, int capacidadMax){
    struct Zona *zona;
    
    if (nombre == NULL || tematica == NULL) return NULL;
    
    zona = (struct Zona *)malloc(sizeof(struct Zona));
    zona->id = id;
    zona->nombre = (char*)malloc((strlen(nombre)+1) * sizeof(char));
    zona->tematica = (char*)malloc((strlen(tematica)+1) * sizeof(char));
    zona->atracciones = crearListaAtracciones(); 

    strcpy(zona->nombre, nombre);
    strcpy(zona->tematica, tematica);
    
    zona->horaInicio = horaInicio;
    zona->horaTermino = horaTermino;
    zona->capacidadMax = capacidadMax;
    
    return zona;
}

/************************
 * FUNCION: crearEntrada
 * DESCRIPCION: Crea e inicializa una entrada con ID, valor, tipo y estado.
 * RETORNO: Retorna un puntero a la estructura Entrada reccien creada.
 ************************/
struct Entrada *crearEntrada(int id, int valor, char *tipo, char *estado){
    struct Entrada *entrada;
    
    if (tipo == NULL || estado == NULL) return NULL;
    
    entrada = (struct Entrada *)malloc(sizeof(struct Entrada));
    entrada->id = id;
    entrada->valor = valor;
    entrada->tipo = (char*)malloc((strlen(tipo)+1) * sizeof(char));
    entrada->estado = (char*)malloc((strlen(estado)+1) * sizeof(char));
    
    strcpy(entrada->tipo, tipo);
    strcpy(entrada->estado, estado);
    
    return entrada;
}


/************************
 * FUNCION: crearNodoEntrada
 * DESCRIPCION: Crea e inicializa un nodo de entrada para la lista enlazada.
 * RETORNO: Retorna un puntero al nodoEntrada.
 ************************/
struct NodoEntrada *crearNodoEntrada(struct Entrada *entrada){
    struct NodoEntrada *nodo = (struct NodoEntrada *)malloc(sizeof(struct NodoEntrada));
    
    nodo->entrada = entrada;
    nodo->ant = NULL;
    nodo->sig = NULL;
    
    return nodo;
}


/************************
 * FUNCION: crearVisitante
 * DESCRIPCION: Crea e inicializa un visitante con sus datos y entrada.
 * RETORNO: Retorna un puntero a la estructura del Visitante.
 ************************/
struct Visitante *crearVisitante(int id, char *nombre, int altura, int edad){
    struct Visitante *visitante;

    if(nombre == NULL){
        return NULL;
    }

    visitante = (struct Visitante *)malloc(sizeof(struct Visitante));
    visitante->id = id;
    visitante->altura = altura;
    visitante->edad = edad;
    visitante->nombre = (char*)malloc((strlen(nombre)+1) * sizeof(char));
    strcpy(visitante->nombre, nombre);

    visitante->entrada = crearNodoEntrada(NULL);
    visitante->dentroParque = 0;
    visitante->atracciones = NULL;
    visitante->totalAtraccionesVisitadas = 0;
    return visitante;
}


/************************
 * FUNCION: crearParque
 * DESCRIPCION: Crea e inicializa el parque con nombre, datos y lista de visitantes.
 * RETORNO: Retorna un puntero a la estructura del Parque.
 *************************/
struct Parque *crearParque(char *nombre, int capacidadMax, int horaInicio, int horaTermino){
    struct Parque *parque = NULL;
    if(nombre == NULL){
        return NULL;
    }
    parque = (struct Parque *)malloc(sizeof(struct Parque));
    parque->nombre = (char*)malloc((strlen(nombre)+1) * sizeof(char));
    parque->raizZonas = NULL; 
    parque->visitantes = crearListaVisitantes();  
    parque->datos = crearDatosParque(capacidadMax, horaInicio, horaTermino); 
    strcpy(parque->nombre, nombre);
    return parque;
}


/*===========================================================
* FUNCIONES LIBERAR MEMORIA
*==========================================================*/

/************************
 * FUNCION: liberarAtraccionHistorial
 * DESCRIPCION: libera la memoria de una atracción usada en historial.
 * RETORNO: nada.
 ************************/
void liberarAtraccionHistorial(struct Atraccion *atraccion){
    if (atraccion == NULL) return; 
    
    free(atraccion->nombre);
    free(atraccion->estado);
    
    if (atraccion->ocupantes != NULL) {
        free(atraccion->ocupantes);
    }
    if (atraccion->filaEspera != NULL) {
        free(atraccion->filaEspera); 
    }
    free(atraccion);
}

/************************
 * FUNCION: liberarListaEspera
 * DESCRIPCION: libera la memoria de la lista de espera y sus nodos.
 * RETORNO: nada.
 ************************/
void liberarListaEspera(struct ListaEspera *lista){
    struct NodoFila *actual;
    struct NodoFila *temp;
    
    if (lista == NULL) return;

    actual = lista->inicio;
    while(actual != NULL){
        temp = actual->sig;
        free(actual);
        actual = temp;
    }
    free(lista);
}


/************************
 * FUNCION: liberarAtraccion
 * DESCRIPCION: Libera la memoria de una atracción, incluyendo ocupantes y lista de espera.
 * RETORNO: Nada.
 ************************/
void liberarAtraccion(struct Atraccion *atraccion){
    if (atraccion == NULL) return;
    
    free(atraccion->nombre);
    free(atraccion->estado);
    free(atraccion->ocupantes);
    liberarListaEspera(atraccion->filaEspera); 
    free(atraccion);
}

/************************
 * FUNCION: liberarListaAtracciones
 * DESCRIPCION: Libera la memoria de la lista de atracciones y sus nodos.
 * RETORNO: Nada.
 ************************/
void liberarListaAtracciones(struct ListaAtracciones *lista){
    struct NodoAtracciones *actual = NULL;
    struct NodoAtracciones *temp = NULL;
    if(lista == NULL){
        return;
    }
    actual = lista->head->sig;
    while(actual != NULL){
        temp = actual;
        actual = actual->sig;
        
        if(temp->atraccion != NULL){
            liberarAtraccion(temp->atraccion);
        }
        free(temp);
    }
    free(lista->head);
    free(lista);
}


/************************
 * FUNCION: liberarEntrada
 * DESCRIPCION: Libera la memoria de una entrada y sus cadenas asociadas.
 * RETORNO: Nada.
 ************************/
void liberarEntrada(struct Entrada *entrada){
    if (entrada == NULL) return;
    
    free(entrada->tipo);
    free(entrada->estado);
    free(entrada);
}


/************************
 * FUNCION: liberarListaEntradas
 * DESCRIPCION: Libera la memoria de la lista enlazada de entradas.
 * RETORNO: Nada.
 ************************/
void liberarListaEntradas(struct NodoEntrada *head){
    struct NodoEntrada *rec = head;
    struct NodoEntrada *temp = NULL;

    while(rec != NULL){
        temp = rec;
        rec = rec->sig;

        if(temp->entrada != NULL){
            liberarEntrada(temp->entrada);
        }

        free(temp);
    }
}


/************************
 * FUNCION: liberarAtraccionesVisitadas
 * DESCRIPCION: Libera la memoria de la lista de atracciones visitadas por un visitante.
 * RETORNO: nada.
 ************************/
void liberarAtraccionesVisitadas(struct NodoAtracciones *head){
    struct NodoAtracciones *rec = head;
    struct NodoAtracciones *temp;
    while(rec != NULL){
        temp = rec;
        rec = rec->sig;
        liberarAtraccionHistorial(temp->atraccion);
        free(temp);
    }
}

/************************
 * FUNCION: liberarVisitante
 * DESCRIPCION: Libera la memoria de un visitante, incluyendo entradas y atracciones visitadas.
 * RETORNO: Nada.
 ************************/
void liberarVisitante(struct Visitante *visitante){
    if (visitante == NULL) return;
    
    free(visitante->nombre);
    liberarListaEntradas(visitante->entrada); 
    liberarAtraccionesVisitadas(visitante->atracciones); 
    free(visitante);
}


/************************
 * FUNCION: liberarListaVisitantes
 * DESCRIPCION: Libera la memoria de la lista de visitantes y sus nodos.
 * RETORNO: Nada.
 ************************/
void liberarListaVisitantes(struct ListaVisitantes  *lista){
    struct NodoVisitante *rec = NULL;
    struct NodoVisitante *temp = NULL;

    if(lista == NULL){
        return;
    }
    rec = lista->head->sig;
    while(rec != NULL){
        temp = rec;
        rec = rec->sig;

        if(temp->visitante != NULL){
            liberarVisitante(temp->visitante);
        }
        free(temp);
    }
    free(lista->head);
    free(lista);
}

/************************
 * FUNCION: liberarZona
 * DESCRIPCION: Libera la memoria de una zona, incluyendo nombre, tematica y lista de atracciones.
 * RETORNO: No retorna valor.
 ************************/
void liberarZona(struct Zona *zona){
    if (zona == NULL) return;
    
    free(zona->nombre);
    free(zona->tematica);
    liberarListaAtracciones(zona->atracciones); 
    free(zona);
}


/************************
 * FUNCION: liberarArbolZonas
 * DESCRIPCION: Libera la memoria del árbol binario de zonas y sus nodos.
 * RETORNO: Nada.
 ************************/
void liberarArbolZonas(struct NodoZona *raiz){
    if (raiz == NULL) return;
    
    liberarArbolZonas(raiz->izq);
    liberarArbolZonas(raiz->der);
    liberarZona(raiz->zona); 
    free(raiz);
}


/************************
 * FUNCION: liberarParque
 * DESCRIPCION: Libera la memoria del parque completo, incluyendo zonas y visitantes.
 * RETORNO: Nada.
 *************************/
void liberarParque(struct Parque *parque){
    if (parque == NULL) return;
    
    free(parque->nombre);
    liberarArbolZonas(parque->raizZonas); 
    liberarListaVisitantes(parque->visitantes); 
    free(parque->datos);
    free(parque);
}

/*============================================================ 
* FUNCIONES BUSCAR E INSERTAR (ÁRBOLES / LISTAS)
*===========================================================*/

/************************
 * FUNCION: buscarNodoZonaPorId
 * DESCRIPCION: Busca un nodo de zona en el arbol binario por su ID.
 * RETORNO: Retorna un puntero a nodoZona encontrado o NULL si no existe.
 ************************/
struct NodoZona *buscarNodoZonaPorId(struct NodoZona *raiz, int id){
    if(raiz == NULL || raiz->zona == NULL) return NULL;

    if (raiz->zona->id == id){
        return raiz;
    }
   else if (id < raiz->zona->id){
        return buscarNodoZonaPorId(raiz->izq, id);
    }
   else{
        return buscarNodoZonaPorId(raiz->der, id);
    }
}


/************************
 * FUNCION: buscarZonaPorId
 * DESCRIPCION: busca una zona en el arbol binario por su ID.
 * RETORNO: retorna un puntero a la zona encontrada o NULL si no existe.
 ************************/
struct Zona *buscarZonaPorId(struct NodoZona *raiz, int id){
    struct NodoZona *nodoEncontrado = buscarNodoZonaPorId(raiz, id);
    if(nodoEncontrado != NULL){
        return nodoEncontrado->zona;
    }
    return NULL;
}


/************************
 * FUNCION: buscarZonaPorNombre
 * DESCRIPCION: busca una zona en el arbol binario comparando su nombre.
 * RETORNO: retorna un puntero a zona encontrada o NULL si no existe.
 ************************/
struct Zona *buscarZonaPorNombre(struct NodoZona *raiz, char *nombre){
    struct Zona *encontrada;

    if(raiz == NULL || raiz->zona == NULL){
        return NULL;
    }

    if(strcmp(raiz->zona->nombre, nombre) == 0){
        return raiz->zona;
    }

    encontrada = buscarZonaPorNombre(raiz->izq, nombre);

    if(encontrada != NULL){
        return encontrada;
    }

    return buscarZonaPorNombre(raiz->der, nombre);
}


/************************
 * FUNCION: insertarZona
 * DESCRIPCION: Inserta una nueva zona en el arbol según su ID.
 * RETORNO: retorna el nodo raiz actualizado.
 ************************/
struct NodoZona *insertarZona(struct NodoZona *nodoActual, struct Zona *nuevaZona){
    if (nuevaZona == NULL) return nodoActual;
    
    if (nodoActual == NULL){
        return crearNodoZona(nuevaZona);
    }

    if(nuevaZona->id < nodoActual->zona->id){
        nodoActual->izq = insertarZona(nodoActual->izq, nuevaZona);
    }
   else if(nuevaZona->id > nodoActual->zona->id){
        nodoActual->der = insertarZona(nodoActual->der, nuevaZona);
    } 

    return nodoActual;
}


/************************
 * FUNCION: buscarAtraccionEnZona
 * DESCRIPCION: busca una atracción dentro de una zona por su codigo.
 * RETORNO: retorna un puntero a la atraccion encontrada o NULL si no existe.
 ************************/
struct Atraccion *buscarAtraccionEnZona(struct Zona *zonaAct, int codigo){
    struct NodoAtracciones *rec;

    if(zonaAct == NULL || zonaAct->atracciones == NULL || zonaAct->atracciones->head == NULL){
        return NULL;
    }

    rec = zonaAct->atracciones->head->sig;
    while(rec != NULL){
        if(rec->atraccion != NULL && rec->atraccion->codigo == codigo){
            return rec->atraccion;
        }
        rec = rec->sig;
    }
    return NULL;
}


/************************
 * FUNCION: buscarAtraccionPorNombreEnZona
 * DESCRIPCION: busca una atraccion dentro de una zona comparando su nombre.
 * RETORNO: retorna un puntero a la atracción encontrada o NULL si no existe.
 ************************/
struct Atraccion *buscarAtraccionPorNombreEnZona(struct Zona *zona, char *nombre){
    struct NodoAtracciones *rec;

    if(zona == NULL || zona->atracciones == NULL || zona->atracciones->head == NULL){
        return NULL;
    }

    rec = zona->atracciones->head->sig;

    while(rec != NULL){
        if(rec->atraccion != NULL && strcmp(rec->atraccion->nombre, nombre) == 0){
            return rec->atraccion;
        }

        rec = rec->sig;
    }

    return NULL;
}


/************************
 * FUNCION: buscarAtraccionEnParque
 * DESCRIPCION: Busca una atracción en todas las zonas del parque por su codigo.
 * RETORNO: retorna un puntero a la atracción encontrada o NULL si no existe.
 ************************/
struct Atraccion *buscarAtraccionEnParque(struct NodoZona *nodoActual, int codigoBuscado){
    struct Atraccion *encontrada;

    if(nodoActual == NULL){
        return NULL;
    }

    encontrada = buscarAtraccionEnZona(nodoActual->zona, codigoBuscado);
    if(encontrada != NULL){
        return encontrada;
    }

    encontrada = buscarAtraccionEnParque(nodoActual->izq, codigoBuscado);
    if(encontrada != NULL){
        return encontrada;
    }

    encontrada = buscarAtraccionEnParque(nodoActual->der, codigoBuscado);
    if(encontrada != NULL){
        return encontrada;
    }

    return NULL;
}


/************************
 * FUNCION: buscarAtraccionPorNombreEnParque
 * DESCRIPCION:busca una atracción en todas las zonas del parque comparando su nombre.
 * RETORNO: retorna un puntero a la atracción encontrada o NULL si no existe.
 ************************/
 struct Atraccion *buscarAtraccionPorNombreEnParque(struct NodoZona *raiz, char *nombre){
    struct Atraccion *encontrada;

    if(raiz == NULL){
        return NULL;
    }

    encontrada = buscarAtraccionPorNombreEnZona(raiz->zona, nombre);

    if(encontrada != NULL){
        return encontrada;
    }

    encontrada = buscarAtraccionPorNombreEnParque(raiz->izq, nombre);

    if(encontrada != NULL){
        return encontrada;
    }

    return buscarAtraccionPorNombreEnParque(raiz->der, nombre);
}


/************************
 * FUNCION: buscarEntradaVisitante
 * DESCRIPCION: Busca una entrada especifica en la lista de entradas de un visitante.
 * RETORNO: Retorna un puntero al nodoEntrada encontrado o NULL si no existe.
 ************************/
struct NodoEntrada *buscarEntradaVisitante(int idBuscada, struct NodoEntrada *actual){
    struct NodoEntrada *rec;

    if(actual == NULL){
        return NULL;
    }

    rec = actual->sig;

    while(rec != NULL){
        if(rec->entrada != NULL){
            if(rec->entrada->id == idBuscada){
                return rec;
            }
        }
        rec = rec->sig;
    }

    return NULL;
}


/************************
 * FUNCION: buscarVisitantePorId
 * DESCRIPCION:  busca un visitante en la lista por su id.
 * RETORNO: retorna un puntero a visitante encontrado o NULL si no existe.
 ************************/
struct Visitante *buscarVisitantePorId(struct ListaVisitantes *lista, int idBuscado){
    struct NodoVisitante *rec;

    if(lista == NULL || lista->head == NULL){
        return NULL;
    }

    rec = lista->head->sig;

    while(rec != NULL){
        if(rec->visitante != NULL && rec->visitante->id == idBuscado){
            return rec->visitante;
        }
        rec = rec->sig;
    }
    return NULL;
}

/************************
 * FUNCION: recolectarVisitantesEnArreglo
 * DESCRIPCION: recorre la lista de visitantes y copia cada puntero en el arreglo recibido en orden de registro
 * RETORNO: nada
 ************************/
void recolectarVisitantesEnArreglo(struct ListaVisitantes *listaVisitantes, struct Visitante **arregloVisitantes){
    struct NodoVisitante *nodoActual;
    int indiceActual;

    indiceActual = 0;
    nodoActual = listaVisitantes->head->sig;

    while(nodoActual != NULL){
        if(nodoActual->visitante != NULL){
            arregloVisitantes[indiceActual] = nodoActual->visitante;
            indiceActual++;
        }
        nodoActual = nodoActual->sig;
    }
}

/************************
 * FUNCION: busquedaBinariaVisitante
 * DESCRIPCION: aplica busqueda binaria sobre el arreglo de visitantes ordenado por ID para encontrar al visitante con el ID buscado
 * RETORNO: retorna puntero al visitante encontrado o NULL si no existe
 ************************/
struct Visitante *busquedaBinariaVisitante(struct Visitante **arregloVisitantes, int totalVisitantes, int idBuscado){
    int limiteInferior;
    int limiteSuperior;
    int indiceMedio;

    limiteInferior = 0;
    limiteSuperior = totalVisitantes - 1;

    while(limiteInferior <= limiteSuperior){
        indiceMedio = (limiteInferior + limiteSuperior) / 2;

        if(arregloVisitantes[indiceMedio]->id == idBuscado){
            /* Visitante encontrado en la mitad actual */
            return arregloVisitantes[indiceMedio];
        }
        else if(arregloVisitantes[indiceMedio]->id < idBuscado){
            /* El ID buscado esta en la mitad derecha */
            limiteInferior = indiceMedio + 1;
        }
        else{
            /* El ID buscado esta en la mitad izquierda */
            limiteSuperior = indiceMedio - 1;
        }
    }
    return NULL;
}


/************************
 * FUNCION: buscarVisitantePorIdBinaria
 * DESCRIPCION: recolecta los visitantes en un arreglo temporal y aplica usqueda binaria para localizar al visitante por su ID
 * RETORNO: retorna puntero al visitante encontrado o NULL si no existe
 ************************/
struct Visitante *buscarVisitantePorIdBinaria(struct ListaVisitantes *listaVisitantes, int idBuscado){
    struct Visitante **arregloVisitantes;
    struct Visitante *visitanteEncontrado;
    int totalVisitantes;

    if(listaVisitantes == NULL || listaVisitantes->head == NULL){
        return NULL;
    }

    totalVisitantes = listaVisitantes->cantidad;

    if(totalVisitantes == 0){
        return NULL;
    }

    /* Reservar arreglo temporal para los punteros de visitantes */
    arregloVisitantes = (struct Visitante **)malloc(totalVisitantes * sizeof(struct Visitante *));
    if(arregloVisitantes == NULL){
        return NULL;
    }

    /* Llenar el arreglo desde la lista enlazada */
    recolectarVisitantesEnArreglo(listaVisitantes, arregloVisitantes);

    /* Aplicar busqueda binaria sobre el arreglo */
    visitanteEncontrado = busquedaBinariaVisitante(arregloVisitantes, totalVisitantes, idBuscado);

    free(arregloVisitantes);
    return visitanteEncontrado;
}

/************************
 * FUNCION: buscarAtraccionPorCodigo
 * DESCRIPCION: busca una atraccion en la lista por su codigo.
 * RETORNO: Retorna un puntero a la atraccion encontrada o NULL si no existe.
 ************************/
struct Atraccion *buscarAtraccionPorCodigo(struct ListaAtracciones *lista, int codigoBuscado){
    struct NodoAtracciones *rec;

    if(lista == NULL || lista->head == NULL){
        return NULL;
    }

    rec = lista->head->sig;
    while(rec != NULL){
        if(rec->atraccion != NULL && rec->atraccion->codigo == codigoBuscado){
            return rec->atraccion;
        }
        rec = rec->sig;
    }

    return NULL;
}

/************************
 * FUNCION: copiarAtraccionParaHistorial
 * DESCRIPCION: Crea una copia de la atraccion original para registrar en historial.
 * RETORNO: retorna un puntero a la atracción copiada o NULL si falla.
 *************************/
struct Atraccion *copiarAtraccionParaHistorial(struct Atraccion *original){
    struct Atraccion *copia;

    if (original == NULL){
        return NULL;
    }

    copia = crearAtraccion(
        original->codigo,
        original->nombre,
        original->alturaMin,
        original->edadMin,
        original->capacidadMax,
        original->tiempoCiclo,
        original->tiempoFueraDeServicio,
        original->admiteFastPass,
        original->estado
    );

    return copia;
}

/* ==================================================================
* FUNCIONES AGREGAR
* ================================================================== */

/************************
 * FUNCION: agregarVisitanteALista
 * DESCRIPCION: Inserta un visitante en la lista doblemente enlazada, manteniendo enlaces.
 * RETORNO: Nada.
 ************************/
void agregarVisitanteALista(struct ListaVisitantes *lista, struct Visitante *visitante){
    struct NodoVisitante *nuevoNodo;

    if(lista == NULL || visitante == NULL || lista->head == NULL){
        return;
    }

    nuevoNodo = crearNodoVisitante(visitante);

    nuevoNodo->ant = lista->tail;
    nuevoNodo->sig = NULL;

    lista->tail->sig = nuevoNodo;
    lista->tail = nuevoNodo;

    lista->cantidad++;
}


/************************
 * FUNCION: agregarEntrada
 * DESCRIPCION: inserta una entrada en la lista enlazada de un visitante.
 * RETORNO: Retorna 1 si se agrega correctamente, 0 en caso contrario.
 ************************/
int agregarEntrada(struct Visitante *visitante, struct Entrada *entrada){
    struct NodoEntrada *nuevo = NULL;
    struct NodoEntrada *temp = NULL;

    if(visitante == NULL || entrada == NULL || visitante->entrada == NULL){
        return 0;
    }

    nuevo = crearNodoEntrada(entrada);
    temp = visitante->entrada;
    while(temp->sig != NULL){
        temp = temp->sig;
    }

    temp->sig = nuevo;
    nuevo->ant = temp;

    return 1;
}


/************************
 * FUNCION: agregarAtraccionALista
 * DESCRIPCION: Inserta una atraccion en la lista doblemente enlazadas.
 * RETORNO: Nada.
 ************************/
int agregarAtraccionALista(struct ListaAtracciones *lista, struct Atraccion *atraccion){
    struct NodoAtracciones *nuevo = NULL;

    if(lista == NULL || atraccion == NULL || lista->head == NULL){
        return 0;
    }

    nuevo = crearNodoAtracciones(atraccion);

    nuevo->ant = lista->tail;
    nuevo->sig = NULL;

    lista->tail->sig = nuevo;
    lista->tail = nuevo;

    lista->cantidad++;
    return 1;
}


/************************
 * FUNCION: agregarAtraccionAZona
 * DESCRIPCION: inserta una atracción en la lista de una zona específica.
 * RETORNO: Retorna 1 si se agrega correctamente, 0 en caso contrario.
 ************************/
int agregarAtraccionAZona(struct Zona *zona, struct Atraccion *atraccion){
    if(zona == NULL || atraccion == NULL) return 0;

    if (buscarAtraccionPorCodigo(zona->atracciones, atraccion->codigo) != NULL){
        return 0;
    }
    return agregarAtraccionALista(zona->atracciones, atraccion);
}


/************************
 * FUNCION: agregarAtraccionVisitada
 * DESCRIPCION: Agrega el elemento recibido a la la lista atraccionVisitada.
 * RETORNO: Nada.
 ************************/
void agregarAtraccionVisitada(struct Visitante *visitante, struct Atraccion *atraccion){
    struct NodoAtracciones *nuevo = NULL;
    struct NodoAtracciones *temp = NULL;
    struct Atraccion *copiaAtraccion = NULL;

    if(visitante == NULL || atraccion == NULL) 
        return;

    copiaAtraccion = copiarAtraccionParaHistorial(atraccion);
    
    nuevo = crearNodoAtracciones(copiaAtraccion);
    
    if(visitante->atracciones == NULL){
        visitante->atracciones = nuevo;
    }else{
        temp = visitante->atracciones;
        while(temp->sig != NULL){
            temp = temp->sig;
        }
        temp->sig = nuevo;
        nuevo->ant = temp;
    }
    visitante->totalAtraccionesVisitadas++;
    return;
}


/************************
 * FUNCION: agregarZonaAParque
 * DESCRIPCION: Agrega una zona a a la estructura parque.
 * RETORNO: Retorna 1 si se agrega correctamente, 0 en caso contrario.
 ************************/
int agregarZonaAParque(struct Parque *parque, struct Zona *zona){
    if(parque == NULL || zona == NULL) return 0;

    if (buscarZonaPorId(parque->raizZonas, zona->id) != NULL){
        return 0;
    }

    parque->raizZonas = insertarZona(parque->raizZonas, zona);
    return 1;
}

/************************
 * FUNCION: agregarAtraccionAZonaDelParque
 * DESCRIPCION: Agrega el elemento recibido a la estructura Zona.
 * RETORNO: Retorna 1 si se agregó correctamente, 0 en caso de error
 ************************/
int agregarAtraccionAZonaDelParque(struct Parque *parque, struct Zona *zona, struct Atraccion *atraccion){
    struct Zona *zonaEncontrada;
    if(parque == NULL || zona == NULL || atraccion == NULL){
        return 0;
    }
        
    zonaEncontrada = buscarZonaPorId(parque->raizZonas, zona->id);
    if(zonaEncontrada == NULL){
        return 0;
    }
        
    return agregarAtraccionAZona(zonaEncontrada, atraccion);
}


/* ==================================================================
* FUNCIONES VALIDAR (RESTRICCIONES Y REGLAS DE NEGOCIO)
* ================================================================== */

/************************
 * FUNCION: parqueTieneCupo
 * DESCRIPCION: Evalua si el parque tiene capacidad disponible para más visitantes.
 * RETORNO: Retorna 1 si hay cupo, 0 si esta lleno o el puntero es NULL.
 ************************/
int parqueTieneCupo(struct Parque *parque){
    if(parque == NULL) return 0;
    if(parque->datos->visitantesActuales < parque->datos->capacidadMax){
        return 1;
    }
    return 0;
}


/************************
 * FUNCION: visitantePuedeSubirAtraccion
 * DESCRIPCION: Valida si un visitante cumple requisitos de edad y altura para subir a una atraccion.
 * RETORNO: Retorna 1 si cumple requisitos, 0 si no cumple o punteros nulos.
 ************************/
int visitantePuedeSubirAtraccion(struct Visitante *visitante, struct Atraccion *atraccion){
    if(visitante == NULL || atraccion == NULL) return 0;
    if(visitante->altura >= atraccion->alturaMin && visitante->edad >= atraccion->edadMin){
        return 1;
    }
    return 0;
}


/************************
 * FUNCION: visitanteTieneEntradaValida
 * DESCRIPCION: verifica si el visitante posee al menos una entrada activa.
 * RETORNO: retorna un int 1 si tiene entrada valida, 0 en caso contrario.
 ************************/
int visitanteTieneEntradaValida(struct Visitante *visitante){
    struct NodoEntrada *rec = NULL;

    if(visitante == NULL || visitante->entrada == NULL){
        return 0;
    }

    rec = visitante->entrada->sig;
    while(rec != NULL){
        if(rec->entrada != NULL && (strcmp(rec->entrada->estado, "activa") == 0 || strcmp(rec->entrada->estado, "Activa") == 0 || strcmp(rec->entrada->estado, "ACTIVA") == 0)){
            return 1;
        }
        rec = rec->sig;
    }
    return 0;
}


/************************
 * FUNCION: atraccionEstaDisponible
 * DESCRIPCION: Evalua si una atracción esta operativa y con capacidad disponible.
 * RETORNO: Retorna 1 si esta disponible, 0 si no lo está.
 ************************/
int atraccionEstaDisponible(struct Atraccion *atraccion){
    if(atraccion == NULL || atraccion->estado == NULL){
        return 0;
    }

    if(strcmp(atraccion->estado, "operativa") == 0 || strcmp(atraccion->estado, "Operativa") == 0 || strcmp(atraccion->estado, "OPERATIVA") == 0){
        if(atraccion->totalOcupados < atraccion->capacidadMax){
            return 1;
        }
    }
    return 0;
}


/************************
 * FUNCION: visitantePuedeEntrarAlParque
 * DESCRIPCION: Valida si un visitante puede ingresar al parque considerando cupo, estado y entrada.
 * RETORNO: Retorna 1 si puede entrar, 0 si no cumple condiciones.
 ************************/
int visitantePuedeEntrarAlParque(struct Parque *parque, struct Visitante *visitante){
    
    if(parque == NULL || visitante == NULL){
        return 0;
    }

    if(!parqueTieneCupo(parque) || visitante->dentroParque){
        return 0;
    }
        
    if(!visitanteTieneEntradaValida(visitante)){
        return 0;
    }
    
    return 1;
}


/************************
 * FUNCION: validarTexto
 * DESCRIPCION: Verifica que el texto recibido no sea nulo ni vacío.
 * RETORNO: Retorna 1 si es valido, 0 si no lo es.
 ************************/
int validarTexto(char *texto){
    if (texto == NULL || strlen(texto) == 0){
        return 0;
    }
    return 1;
}


/************************
 * FUNCION: validarCapacidad
 * DESCRIPCION: Verifica que la capacidad ingresada sea mayor a cero.
 * RETORNO: Retorna 1 si es valida, 0 si no lo es.
 ************************/
int validarCapacidad(int capacidad){
    if (capacidad <= 0){
        return 0;
    }
    return 1;
}

/************************
 * FUNCION: validarHorario
 * DESCRIPCION: Valida que las horas recibidas estén en formato correcto y que inicio < término.
 * RETORNO: Retorna 1 si el horario es valido, 0 si no lo es.
 ************************/
int validarHorario(int horaInicio, int horaTermino){
    int horaI;
    int minI;
    int horaT;

    int minT;

    horaI = horaInicio / 100;
    minI = horaInicio % 100;

    horaT = horaTermino / 100;
    minT = horaTermino % 100;

    if (horaI < 0 || horaI > 23 || minI < 0 || minI > 59){
        return 0;
    }

    if (horaT < 0 || horaT > 23 || minT < 0 || minT > 59){
        return 0;
    }

    if (horaInicio >= horaTermino){
        return 0;
    }
    return 1;
}


/************************
 * FUNCION: validarEstadoAtraccion
 * DESCRIPCION: Verifica que el estado de la atracción corresponda a uno permitido.
 * RETORNO: Retorna 1 si es valido, 0 si no lo es.
 ************************/
int validarEstadoAtraccion(char *estado){
    if (estado == NULL){
        return 0;
    }
    if (strcmp(estado, "operativa") == 0 || strcmp(estado, "mantenimiento") == 0 || strcmp(estado, "cerrada") == 0 || strcmp(estado, "fuera de servicio") == 0) {
        return 1;
    }
    return 0;
}


/************************
 * FUNCION: validarDatosDeAtraccion
 * DESCRIPCION: Valida nombre, requisitos y estado de una atraccion antes de crearlo.
 * RETORNO: Retorna 1 si los datos son validos, 0 si no lo son.
 ************************/
int validarDatosDeAtraccion(char *nombre, int alturaMin, int edadMin, int capacidadMax, int tiempoCiclo, int tiempoFueraDeServicio, char *estado){
    if (!validarTexto(nombre)){
        return 0;
    }
    if (alturaMin < 0 || edadMin < 0 || capacidadMax <= 0 || tiempoCiclo <= 0 || tiempoFueraDeServicio < 0){
        return 0;
    }
    if (!validarEstadoAtraccion(estado)){
        return 0;
    }
    return 1;
}

/************************
 * FUNCION: validarDatosZona
 * DESCRIPCION: Valida nombre, tematica, horario y capacidad de una zona antes de crearla.
 * RETORNO: Retorna 1 si los datos son validos, 0 si no lo son.
 ************************/
int validarDatosZona(char *nombre, char *tematica, int horaInicio, int horaTermino, int capacidadMax){
    if (!validarTexto(nombre) || !validarTexto(tematica)){
        return 0;
    }
    if (!validarHorario(horaInicio, horaTermino)){
        return 0;
    }
    if (!validarCapacidad(capacidadMax)){
        return 0;
    }
    return 1;
}

/* ==================================================================
* FUNCIONES MODIFICAR / CAMBIAR
* ================================================================== */

/************************
 * FUNCION: cambiarNombreAtraccion
 * DESCRIPCION: modifica el nombre de una atraccion si el nuevo valor es valido
 * RETORNO: retorna 1 si se cambio correctamente, 0 si hubo error
 ************************/
int cambiarNombreAtraccion(struct Atraccion *atraccion, char *nuevoNombre){
    char *nuevoTexto;
    
    if (atraccion == NULL || !validarTexto(nuevoNombre)){
        return 0;
    }
    nuevoTexto = (char *)malloc((strlen(nuevoNombre)+1) * sizeof(char));

    strcpy(nuevoTexto, nuevoNombre);
    free(atraccion->nombre);
    atraccion->nombre = nuevoTexto;
    return 1;
}

/************************
 * FUNCION: cambiarEstadoAtraccion
 * DESCRIPCION: modifica el estado de una atraccion si el nuevo valor es valido
 * RETORNO: retorna 1 si se cambio correctamente, 0 si hubo error
 ************************/
int cambiarEstadoAtraccion(struct Atraccion *atraccion, char *nuevoEstado){
    char *nuevoTexto;

    if (atraccion == NULL || !validarEstadoAtraccion(nuevoEstado)){
        return 0;
    }
    nuevoTexto = (char *)malloc((strlen(nuevoEstado)+1) * sizeof(char));
    strcpy(nuevoTexto, nuevoEstado);
    free(atraccion->estado);
    atraccion->estado = nuevoTexto;
    return 1;
}

/************************
 * FUNCION: cambiarAlturaMinAtraccion
 * DESCRIPCION: modifica la altura minima de una atraccion si el nuevo valor es valido
 * RETORNO: retorna 1 si se cambio correctamente, 0 si hubo error
 ************************/
int cambiarAlturaMinAtraccion(struct Atraccion *atraccion, int nuevaAlturaMin){
    if (atraccion == NULL || nuevaAlturaMin < 0){
        return 0;
    }
    atraccion->alturaMin = nuevaAlturaMin;
    return 1;
}

/************************
 * FUNCION: cambiarEdadMinAtraccion
 * DESCRIPCION: modifica la edad minima de una atraccion si el nuevo valor es valido
 * RETORNO: retorna 1 si se cambio correctamente, 0 si hubo error
 ************************/
int cambiarEdadMinAtraccion(struct Atraccion *atraccion, int nuevaEdadMin){
    if (atraccion == NULL || nuevaEdadMin < 0){
        return 0;
    }
    atraccion->edadMin = nuevaEdadMin;
    return 1;
}

/************************
 * FUNCION: cambiarTiempoCicloAtraccion
 * DESCRIPCION: modifica el tiempo de ciclo de una atraccion si el nuevo valor es valido
 * RETORNO: retorna 1 si se cambio correctamente, 0 si hubo error
 ************************/
int cambiarTiempoCicloAtraccion(struct Atraccion *atraccion, int nuevoTiempoCiclo){
    if (atraccion == NULL || nuevoTiempoCiclo <= 0){
        return 0;
    }
    atraccion->tiempoCiclo = nuevoTiempoCiclo;
    return 1;
}

/************************
 * FUNCION: cambiarTiempoFueraDeServicioAtraccion
 * DESCRIPCION: modifica el tiempo fuera de servicio de una atraccion si el nuevo valor es valido
 * RETORNO: retorna 1 si se cambio correctamente, 0 si hubo error
 ************************/
int cambiarTiempoFueraDeServicioAtraccion(struct Atraccion *atraccion, int nuevoTiempoFueraDeServicio){
    if (atraccion == NULL || nuevoTiempoFueraDeServicio < 0){
        return 0;
    }
    atraccion->tiempoFueraDeServicio = nuevoTiempoFueraDeServicio;
    return 1;
}

/************************
 * FUNCION: cambiarFastPassAtraccion
 * DESCRIPCION: modifica la opcion de fast pass de una atraccion si el nuevo valor es valido
 * RETORNO: retorna 1 si se cambio correctamente, 0 si hubo error
 ************************/
int cambiarFastPassAtraccion(struct Atraccion *atraccion, int nuevoAdmiteFastPass){
    if (atraccion == NULL || (nuevoAdmiteFastPass != 0 && nuevoAdmiteFastPass != 1)){
        return 0;
    }
    atraccion->admiteFastPass = nuevoAdmiteFastPass;
    return 1;
}

/************************
 * FUNCION: cambiarCapacidadMaxAtraccion
 * DESCRIPCION: modifica la capacidad maxima de una atraccion si el nuevo valor es valido
 * RETORNO: retorna 1 si se cambio correctamente, 0 si hubo error
 ************************/
int cambiarCapacidadMaxAtraccion(struct Atraccion *atraccion, int nuevaCapacidadMax){
    struct Visitante **nuevoArreglo;
    int i;

    if (atraccion == NULL || nuevaCapacidadMax <= 0){
        return 0;
    }

    if (nuevaCapacidadMax < atraccion->totalOcupados){
        return 0;
    }

    nuevoArreglo = (struct Visitante **)malloc(nuevaCapacidadMax * sizeof(struct Visitante *));

    for(i = 0; i < nuevaCapacidadMax; i++){
        nuevoArreglo[i] = NULL;
    }
    for(i = 0; i < nuevaCapacidadMax && i < atraccion->capacidadMax; i++){
        nuevoArreglo[i] = atraccion->ocupantes[i];
    }
    free(atraccion->ocupantes);
    atraccion->ocupantes = nuevoArreglo;
    atraccion->capacidadMax = nuevaCapacidadMax;
    return 1;
}


/************************
 * FUNCION: cambiarDatosAtraccion
 * DESCRIPCION: modifica todos los datos principales de una atraccion si los nuevos valores son validos
 * RETORNO: retorna 1 si se cambiaron correctamente, 0 si hubo error
 ************************/
int cambiarDatosAtraccion(struct Atraccion *atraccion, char *nuevoNombre, int nuevaAlturaMin, int nuevaEdadMin, int nuevaCapacidadMax, int nuevoTiempoCiclo, int nuevoTiempoFueraDeServicio, int nuevoAdmiteFastPass, char *nuevoEstado){
    if(atraccion == NULL){
        return 0;
    }

    if(!validarDatosDeAtraccion(nuevoNombre, nuevaAlturaMin, nuevaEdadMin, nuevaCapacidadMax, nuevoTiempoCiclo, nuevoTiempoFueraDeServicio, nuevoEstado)){
        return 0;
    }

    if(nuevoAdmiteFastPass != 0 && nuevoAdmiteFastPass != 1){
        return 0;
    }

    if(nuevaCapacidadMax < atraccion->totalOcupados){
        return 0;
    }

    if(!cambiarCapacidadMaxAtraccion(atraccion, nuevaCapacidadMax)){
        return 0;
    }

    if(!cambiarNombreAtraccion(atraccion, nuevoNombre)){
        return 0;
    }


    if(!cambiarEstadoAtraccion(atraccion, nuevoEstado)){
        return 0;
    }

    cambiarAlturaMinAtraccion(atraccion, nuevaAlturaMin);
    cambiarEdadMinAtraccion(atraccion, nuevaEdadMin);
    cambiarTiempoCicloAtraccion(atraccion, nuevoTiempoCiclo);
    cambiarTiempoFueraDeServicioAtraccion(atraccion, nuevoTiempoFueraDeServicio);
    cambiarFastPassAtraccion(atraccion, nuevoAdmiteFastPass);

    return 1;
}


/************************
 * FUNCION: cambiarNombreZona
 * DESCRIPCION: modifica el nombre de una zona si el nuevo valor es valido
 * RETORNO: retorna 1 si se cambio correctamente, 0 si hubo error
 ************************/
int cambiarNombreZona(struct Zona *zona, char *nuevoNombre){
    char *nuevoTexto;
    if (zona == NULL || !validarTexto(nuevoNombre)){
        return 0;
    }

    nuevoTexto = (char *)malloc((strlen(nuevoNombre)+1) * sizeof(char));

    strcpy(nuevoTexto, nuevoNombre);
    free(zona->nombre);
    zona->nombre = nuevoTexto;
    return 1;
}

/************************
 * FUNCION: cambiarTematicaZona
 * DESCRIPCION: modifica la tematica de una zona si el nuevo valor es valido
 * RETORNO: retorna 1 si se cambio correctamente, 0 si hubo error
 ************************/
int cambiarTematicaZona(struct Zona *zona, char *nuevaTematica){
    char *nuevoTexto;

    if (zona == NULL || !validarTexto(nuevaTematica)){
        return 0;
    }

    nuevoTexto = (char *)malloc((strlen(nuevaTematica)+1) * sizeof(char));

    strcpy(nuevoTexto, nuevaTematica);
    free(zona->tematica);
    zona->tematica = nuevoTexto;
    return 1;
}


/************************
 * FUNCION: cambiarHorarioZona
 * DESCRIPCION: modifica el horario de una zona si los nuevos valores son validos
 * RETORNO: retorna 1 si se cambio correctamente, 0 si hubo error
 ************************/
int cambiarHorarioZona(struct Zona *zona, int nuevoHoraInicio, int nuevoHoraTermino){
    if (zona == NULL || !validarHorario(nuevoHoraInicio, nuevoHoraTermino)){
        return 0;
    }
    zona->horaInicio = nuevoHoraInicio;
    zona->horaTermino = nuevoHoraTermino;
    return 1;
}


/************************
 * FUNCION: cambiarCapacidadMaxZona
 * DESCRIPCION: modifica la capacidad maxima de una zona si el nuevo valor es valido
 * RETORNO: retorna 1 si se cambio correctamente, 0 si hubo error
 ************************/
int cambiarCapacidadMaxZona(struct Zona *zona, int nuevaCapacidadMax){
    if (zona == NULL || nuevaCapacidadMax <= 0){
        return 0;
    }
    zona->capacidadMax = nuevaCapacidadMax;
    return 1;
}

/************************
 * FUNCION: cambiarDatosZona
 * DESCRIPCION: modifica todos los datos principales de una zona si los nuevos valores son validos
 * RETORNO: retorna 1 si se cambiaron correctamente, 0 si hubo error
 ************************/
int cambiarDatosZona(struct Zona *zona, char *nuevoNombre, char *nuevaTematica, int nuevoHoraInicio, int nuevoHoraTermino, int nuevaCapacidadMax){
    if(zona == NULL){
        return 0;
    }

    if(!validarDatosZona(nuevoNombre, nuevaTematica, nuevoHoraInicio, nuevoHoraTermino, nuevaCapacidadMax)){
        return 0;
    }

    if(!cambiarNombreZona(zona, nuevoNombre)){
        return 0;
    }

    if(!cambiarTematicaZona(zona, nuevaTematica)){
        return 0;
    }

    if(!cambiarHorarioZona(zona, nuevoHoraInicio, nuevoHoraTermino)){
        return 0;
    }

    if(!cambiarCapacidadMaxZona(zona, nuevaCapacidadMax)){
        return 0;
    }

    return 1;
}


/************************
 * FUNCION: cambiarEstadoEntrada
 * DESCRIPCION: cambia el estado de una entrada de un visitante si el nuevo valor es valido
 * RETORNO: retorna 1 si se cambio correctamente, 0 si hubo error
 ************************/
int cambiarEstadoEntrada(struct Visitante *visitante, int idEntrada, char *nuevoEstado){
    struct NodoEntrada *entradaEncontrada;
    char *estadoCopia;

    if(visitante == NULL || visitante->entrada == NULL || nuevoEstado == NULL){
        return 0;
    }

    if(validarEstadoEntrada(nuevoEstado) == 0){
        return 0;
    }

    entradaEncontrada = buscarEntradaVisitante(idEntrada, visitante->entrada);
    if(entradaEncontrada == NULL || entradaEncontrada->entrada == NULL){
        return 0;
    }

    estadoCopia = (char *)malloc((strlen(nuevoEstado) + 1) * sizeof(char));
    strcpy(estadoCopia, nuevoEstado);

    free(entradaEncontrada->entrada->estado);
    entradaEncontrada->entrada->estado = estadoCopia;

    return 1;
}


/* ==================================================================
* FUNCIONES LEER
* ================================================================== */

/************************
 * FUNCION: leerEntero
 * DESCRIPCION: solicita un numero entero al usuario y valida que sea correcto
 * RETORNO: retorna el numero ingresado
 ************************/
int leerEntero(char *mensaje){
    char entrada[100];
    int i;
    int numero = 0;
    int repetir = 1; /* Variable de control del ciclo */

    while(repetir){
        printf("%s", mensaje);
        scanf(" %99s", entrada);

        i = 0;
        if (entrada[i] == '\0'){
            printf("Entrada invalida. Debe ingresar un numero entero.\n");
        }else{
            int esValido = 1;
            while(entrada[i] != '\0' && esValido == 1){
                if (entrada[i] < '0' || entrada[i] > '9'){
                    printf("\nEntrada invalida. Debe ingresar solo numeros.\n\n");
                    esValido = 0; /* Esto hace que el ciclo interno termine naturalmente */
                }
                i++;
            }
            /* Si pasó la validación de caracteres, convertimos y terminamos el bucle principal */
            if (esValido == 1) {
                sscanf(entrada, "%d", &numero);
                repetir = 0; /* Salimos del ciclo limpiamente sin usar break */
            }
        }
    }
    return numero;
}

/************************
 * FUNCION: leerOpcionBinaria
 * DESCRIPCION: solicita al usuario una opcion binaria (0 o 1) y valida que sea correcta
 * RETORNO: retorna 0 o 1 segun la opcion ingresada
 ************************/
int leerOpcionBinaria(char *mensaje){
    int opcion;

    while(1){
        opcion = leerEntero(mensaje);

        if (opcion == 0 || opcion == 1){
            return opcion;
        }
        printf("Solo puede ingresar 1 o 0.\n");
    }
}

/************************
 * FUNCION: leerTexto
 * DESCRIPCION: solicita un texto al usuario y lo guarda en la variable destino
 * RETORNO: nada
 ************************/
void leerTexto(char *mensaje, char *destino){
    printf("%s", mensaje);
    scanf(" %99[^\n]", destino);
}

/************************
 * FUNCION: leerHora
 * DESCRIPCION: solicita una hora al usuario en formato hhmm o hh:mm y valida que sea correcta
 * RETORNO: retorna la hora en formato entero hhmm
 ************************/
int leerHora(char *mensaje){
    char entrada[100];
    char digitos[5];
    int i;
    int j;
    int horas; 
    int minutos;
    int horaFinal;

    /* Variables de control para eliminar while(1), break y continue */
    int horaValida = 0; 
    int errorDetectado;

    while(horaValida == 0){
        printf("%s", mensaje);
        scanf(" %99s", entrada);

        j = 0;
        i = 0;
        errorDetectado = 0;
        /* El for se detiene si llega al final del string O si detectamos un error */
        while(entrada[i] != '\0' && errorDetectado == 0){
            if (entrada[i] >= '0' && entrada[i] <= '9'){
                if (j >= 4){
                    j = -1;       
                    errorDetectado = 1; 
                } else {
                    digitos[j] = entrada[i];
                    j++;
                }
            }
            else if (entrada[i] == ':' || entrada[i] == '-' || entrada[i] == '/'){
                /* Separador permitido, no hace nada */
            }
            else{
                printf("Entrada invalida. Use formato hhmm o hh:mm.\n");
                j = -1;            
                errorDetectado = 1; 
            }
            i++;
        }
        if (j != -1){
            if (j != 4){
                printf("Entrada invalida. La hora debe tener exactamente 4 digitos.\n");
            } else {
                digitos[4] = '\0';
                horas = (digitos[0] - '0') * 10 + (digitos[1] - '0');
                minutos = (digitos[2] - '0') * 10 + (digitos[3] - '0');
                if (horas > 23 || minutos > 59){
                    printf("Hora invalida. Use una hora entre 0000 y 2359.\n");
                } else {
                    horaFinal = horas * 100 + minutos;
                    horaValida = 1; 
                }
            }
        }
    }
    return horaFinal;
}

/************************
 * FUNCION: leerDatosZona
 * DESCRIPCION: solicita al usuario los datos de una zona y valida que sean correctos
 * RETORNO: retorna un puntero a la estructura zona creada
 ************************/
struct Zona *leerDatosZona(struct Parque *parque){
    char nombre[100];
    char tematica[100];
    int horaInicio;
    int horaTermino;
    int capacidadMax;
    int id;
    int datosValidos;


    do{
        leerTexto("Ingrese el nombre de la zona: ", nombre);
        leerTexto("Ingrese la tematica de la zona: ", tematica);
        horaInicio = leerHora("Ingrese la hora de inicio de la zona, ejemplo 0900 o 09:00: ");
        horaTermino = leerHora("Ingrese la hora de termino de la zona, ejemplo 1800 o 18:00: ");
        capacidadMax = leerEntero("Ingrese la capacidad maxima de la zona: ");
        datosValidos = validarDatosZona(nombre, tematica, horaInicio, horaTermino, capacidadMax);

        if(!datosValidos){
            printf("\nDatos invalidos. Revise nombre, tematica, horario y capacidad.\n\n");
        }

    }while(!datosValidos);

    id = generarIdZona(parque);
    return crearZona(id, nombre, tematica, horaInicio, horaTermino, capacidadMax);
}


/************************
 * FUNCION: leerYAgregarZonaAParque
 * DESCRIPCION: solicita datos de una zona y la agrega al parque si es valida
 * RETORNO: retorna 1 si se agrego correctamente, 0 si hubo error
 ************************/
int leerYAgregarZonaAParque(struct Parque *parque){
    struct Zona *zona;

    if(parque == NULL){
        return 0;
    }

    zona = leerDatosZona(parque);

    if(zona == NULL){
        printf("No se pudo crear la zona.\n");
        return 0;
    }

    if(!agregarZonaAParque(parque, zona)){
        liberarZona(zona);
        printf("No se pudo agregar la zona al parque.\n");
        return 0;
    }
    printf("\nZona agregada correctamente.\n");
    return 1;
}

/************************
 * FUNCION: leerVariasZonasAParque
 * DESCRIPCION: solicita varias zonas al usuario y las agrega al parque
 * RETORNO: retorna la cantidad de zonas agregadas
 ************************/
int leerVariasZonasAParque(struct Parque *parque){
    int cantidad;
    int i;
    int agregadas;

    if(parque == NULL){
        return 0;
    }
    cantidad = leerEntero("Cuantas zonas desea agregar?: ");
    agregadas = 0;

    for(i = 0; i < cantidad; i++){
        printf("\n=== Zona %d ===\n", i+1);
        if(leerYAgregarZonaAParque(parque)){
            agregadas++;
        }
    }
    return agregadas;
}

/************************
 * FUNCION: leerDatosAtraccion
 * DESCRIPCION: solicita al usuario los datos de una atraccion y valida que sean correctos
 * RETORNO: retorna un puntero a la estructura atraccion creada
 ************************/
struct Atraccion *leerDatosAtraccion(){
    char nombre[100];
    int alturaMin;
    int edadMin;
    int capacidadMax;
    int tiempoCiclo;
    int estuvoFueraDeServicio;
    int tiempoFueraDeServicio;
    int admiteFastPass;
    int codigo;
    char estado[100];

    do{
        leerTexto("Ingrese el nombre de la atraccion: ", nombre);
        alturaMin = leerEntero("Ingrese la altura minima requerida en cm: ");
        edadMin = leerEntero("Ingrese la edad minima requerida: ");
        capacidadMax = leerEntero("Ingrese la capacidad maxima de la atraccion: ");
        tiempoCiclo = leerEntero("Ingrese el tiempo de ciclo en minutos: ");
        estuvoFueraDeServicio = leerOpcionBinaria("La atraccion estuvo fuera de servicio? 1 si, 0 no: ");
        tiempoFueraDeServicio = 0;
        if (estuvoFueraDeServicio){
            tiempoFueraDeServicio = leerEntero("Ingrese el tiempo fuera de servicio en minutos: ");
        }
        admiteFastPass = leerOpcionBinaria("La atraccion admite Fast Pass? 1 si, 0 no: ");
        leerTexto("Ingrese el estado de la atraccion (operativa, mantenimiento, cerrada, fuera de servicio): ", estado);
        if (!validarDatosDeAtraccion(nombre, alturaMin, edadMin, capacidadMax, tiempoCiclo, tiempoFueraDeServicio, estado)){
            printf("\nDatos invalidos. Por favor, ingrese los datos correctamente.\n\n");
        }
    }while(!validarDatosDeAtraccion(nombre, alturaMin, edadMin, capacidadMax, tiempoCiclo, tiempoFueraDeServicio, estado));

    codigo = generarCodigoAtraccion();
    return crearAtraccion(codigo, nombre, alturaMin, edadMin, capacidadMax, tiempoCiclo, tiempoFueraDeServicio, admiteFastPass, estado);
}

/************************
 * FUNCION: leerYAgregarAtraccionAZona
 * DESCRIPCION: solicita datos de una atraccion y la agrega a una zona del parque
 * RETORNO: retorna 1 si se agrego correctamente, 0 si hubo error
 ************************/
int leerYAgregarAtraccionAZona(struct Parque *parque){
    int idZona;
    struct Zona *zona;
    struct Atraccion *atraccion;

    if(parque == NULL){
        return 0;
    }
    idZona = leerEntero("Ingrese ID de la zona donde quiere agregar la atraccion: ");
    zona = buscarZonaPorId(parque->raizZonas, idZona);

    if(zona == NULL){
        printf("Zona no encontrada.\n");
        return 0;
    }

    atraccion = leerDatosAtraccion();

    if(atraccion == NULL){
        printf("No se pudo crear la atraccion.\n");
        return 0;
    }

    if(!agregarAtraccionAZonaDelParque(parque, zona, atraccion)){
        liberarAtraccion(atraccion);
        printf("No se pudo agregar la atraccion a la zona.\n");
        return 0;
    }

    printf("\nAtraccion agregada correctamente.\n");
    return 1;
}

/************************
 * FUNCION: leerVariasAtraccionesAZona
 * DESCRIPCION: solicita varias atracciones al usuario y las agrega a una zona del parque
 * RETORNO: retorna la cantidad de atracciones agregadas
 ************************/
int leerVariasAtraccionesAZona(struct Parque *parque){
    int cantidad;
    int i;
    int agregadas;

    if(parque == NULL){
        return 0;
    }

    cantidad = leerEntero("Cuantas atracciones desea agregar?: ");
    agregadas = 0;

    for(i = 0; i < cantidad; i++){
        printf("\n=== Atraccion %d ===\n", i+1);
        if(leerYAgregarAtraccionAZona(parque)){
            agregadas++;
        }
    }
    return agregadas;
}

/* ==================================================================
* FUNCIONES QUITAR
* ================================================================== */

/************************
 * FUNCION: quitarVisitanteDeLista
 * DESCRIPCION: quita un visitante de la lista ajustando referencias
 * RETORNO: retorna un puntero al visitante eliminado o NULL si no existe
 ************************/
struct Visitante *quitarVisitanteDeLista(struct ListaVisitantes *lista, int idBuscado){
    struct NodoVisitante *actual;
    struct Visitante *visitanteEliminado;

    if(lista == NULL || lista->head == NULL){
        return NULL;
    }
    actual = lista->head->sig;
    while(actual != NULL){
        if(actual->visitante != NULL){
            if(actual->visitante->id == idBuscado){
                visitanteEliminado = actual->visitante;

                actual->ant->sig = actual->sig;
                if(actual->sig != NULL){
                    actual->sig->ant = actual->ant;
                }else{
                    lista->tail = actual->ant;
                    lista->tail->sig = NULL;
                }
                free(actual);
                lista->cantidad--;
                return visitanteEliminado;
            }
        }
        actual = actual->sig;
    }
   return NULL;
}

/************************
 * FUNCION: quitarAtraccionDeLista
 * DESCRIPCION: quita una atraccion de la lista ajustando referencias
 * RETORNO: retorna un puntero a la atraccion eliminada o NULL si no existe
 ************************/
struct Atraccion *quitarAtraccionDeLista(struct ListaAtracciones *lista, int codigoBuscado){
    struct NodoAtracciones *actual;
    struct Atraccion *atraccionEliminada;

    if(lista == NULL || lista->head == NULL){
        return NULL;
    }

    actual = lista->head->sig;
    while(actual != NULL){
        if(actual->atraccion != NULL){
            if(actual->atraccion->codigo == codigoBuscado){
                atraccionEliminada = actual->atraccion;

                actual->ant->sig = actual->sig;
                if(actual->sig != NULL){
                    actual->sig->ant = actual->ant;
                }else{
                    lista->tail = actual->ant;
                    lista->tail->sig = NULL;
                }
                free(actual);
                lista->cantidad--;
                return atraccionEliminada;
            }
        }
        actual = actual->sig;
    }
    return NULL;
}

/************************
 * FUNCION: extraerMenorNodoZona
 * DESCRIPCION: extrae el nodo con menor id de un arbol de zonas
 * RETORNO: retorna un puntero al nodo actualizado o NULL si no existe
 ************************/
struct NodoZona *extraerMenorNodoZona(struct NodoZona *raiz, struct NodoZona **menor){
    if (raiz==NULL){
        *menor = NULL;
        return NULL;
    }

    if (raiz->izq == NULL){
        *menor = raiz;
        return raiz->der;
    }
    raiz->izq = extraerMenorNodoZona(raiz->izq, menor);
    return raiz;
}

/************************
 * FUNCION: quitarZonaDeArbolRec
 * DESCRIPCION: quita una zona del arbol binario ajustando referencias
 * RETORNO: retorna un puntero al nodo actualizado o NULL si no existe
 ************************/
struct NodoZona *quitarZonaDeArbolRec(struct NodoZona *raiz, int idBuscado, struct Zona **zonaQuitada){
    struct NodoZona *temp;
    struct NodoZona *menor;

    if (raiz == NULL){
        return NULL;
    }

    if (idBuscado < raiz->zona->id){
        raiz->izq = quitarZonaDeArbolRec(raiz->izq, idBuscado, zonaQuitada);
    }
   else if (idBuscado > raiz->zona->id){
        raiz->der = quitarZonaDeArbolRec(raiz->der, idBuscado, zonaQuitada);
    }
   else{
        *zonaQuitada = raiz->zona;

        if (raiz->izq == NULL && raiz->der == NULL){
            free(raiz);
            return NULL;
        }
        
        if (raiz->izq == NULL){
            temp = raiz->der;
            free(raiz);
            return temp;
        }

        if (raiz->der == NULL){
            temp = raiz->izq;
            free(raiz);
            return temp;
        }

        menor = NULL;
        raiz->der = extraerMenorNodoZona(raiz->der, &menor);
        menor->izq = raiz->izq;
        menor->der = raiz->der;
        free(raiz);
        return menor;
    }
    return raiz;
}


/************************
 * FUNCION: quitarZonaDeArbol
 * DESCRIPCION: quita una zona del arbol del parque ajustando referencias
 * RETORNO: retorna un puntero a la zona eliminada o NULL si no existe
 ************************/
struct Zona *quitarZonaDeArbol(struct Parque *parque, int idBuscado){
    struct Zona *zonaQuitada = NULL;

    if (parque == NULL){
        return NULL;
    }

    parque->raizZonas = quitarZonaDeArbolRec(parque->raizZonas, idBuscado, &zonaQuitada);
    
    if (zonaQuitada != NULL){
        return zonaQuitada;
    }
    return NULL;    
}


/* ==================================================================
* FUNCIONES ELIMINAR
* ================================================================== */

/************************
 * FUNCION: eliminarAtraccionDeLista
 * DESCRIPCION: elimina una atraccion de la lista y libera su memoria
 * RETORNO: retorna 1 si se elimino correctamente, 0 si hubo error
 ************************/
int eliminarAtraccionDeLista(struct ListaAtracciones *lista, int codigoBuscado){
    struct Atraccion *atraccionEliminada = quitarAtraccionDeLista(lista, codigoBuscado);
    if(atraccionEliminada != NULL){
        liberarAtraccion(atraccionEliminada);
        return 1;
    }
    return 0;
}

/************************
 * FUNCION: eliminarAtraccionDeZona
 * DESCRIPCION: elimina una atraccion de una zona y libera su memoria
 * RETORNO: retorna 1 si se elimino correctamente, 0 si hubo error
 ************************/
int eliminarAtraccionDeZona(struct Zona *zona, int codigoAtraccion){
    if (zona == NULL){
        return 0;
    }

    return eliminarAtraccionDeLista(zona->atracciones, codigoAtraccion);
}


/************************
 * FUNCION: eliminarAtraccionDeParque
 * DESCRIPCION: elimina una atraccion de cualquier zona del parque
 * RETORNO: retorna 1 si se elimino correctamente, 0 si hubo error
 ************************/
int eliminarAtraccionDeParque(struct NodoZona *raiz, int codigoAtraccion){
    if (raiz == NULL){
        return 0;
    }

    if (eliminarAtraccionDeZona(raiz->zona, codigoAtraccion)){
        return 1;    }

    if (eliminarAtraccionDeParque(raiz->izq, codigoAtraccion)){
        return 1;
    }
    if (eliminarAtraccionDeParque(raiz->der, codigoAtraccion)){
        return 1;
    }
    return 0;
}

/************************
 * FUNCION: eliminarZonaDeArbol
 * DESCRIPCION: elimina una zona del arbol del parque y libera su memoria
 * RETORNO: retorna 1 si se elimino correctamente, 0 si hubo error
 ************************/
int eliminarZonaDeArbol(struct Parque *parque, int idZona){
    struct Zona *zonaQuitada;

    if (parque == NULL){
        return 0;
    }

    zonaQuitada = quitarZonaDeArbol(parque, idZona);
    if (zonaQuitada == NULL){
        return 0;
    }
    liberarZona(zonaQuitada);
    return 1;
}

/************************
 * FUNCION: eliminarVisitanteDeLista
 * DESCRIPCION: elimina un visitante de la lista y libera su memoria
 * RETORNO: retorna 1 si se elimino correctamente, 0 si hubo error
 ************************/
int eliminarVisitanteDeLista(struct ListaVisitantes *lista, int idBuscado){
    struct Visitante *visitanteEliminado = quitarVisitanteDeLista(lista, idBuscado);
    if(visitanteEliminado != NULL){
        liberarVisitante(visitanteEliminado);
        return 1;
    }
    return 0;
}

/* ==================================================================
    FUNCIONES MOSTRAR
* ================================================================== */

/************************
 * FUNCION: mostrarEntrada
 * DESCRIPCION: muestra por pantalla los datos de una entrada
 * RETORNO: nada
 ************************/
void mostrarEntrada(struct Entrada *entrada){
    if(entrada == NULL){
        printf("Entrada no encontrada.\n");
        return;
    }
    printf("ID: %d | Tipo: %s | Valor: %d | Estado: %s\n", entrada->id, entrada->tipo, entrada->valor, entrada->estado);
}

/************************
 * FUNCION: mostrarEntradasVisitante
 * DESCRIPCION: muestra todas las entradas asociadas a un visitante
 * RETORNO: nada
 ************************/
void mostrarEntradasVisitante(struct Visitante *visitante){
    struct NodoEntrada *rec = NULL;

    if(visitante == NULL){
        return;
    }

    if(visitante->entrada == NULL || visitante->entrada->sig == NULL){
        printf("El visitante %s no tiene entradas.\n", visitante->nombre);
        return;
    }

    rec = visitante->entrada->sig;
    printf("\nEntradas del visitante %s:\n", visitante->nombre);
    while(rec != NULL){
        mostrarEntrada(rec->entrada);
        rec = rec->sig;
    }
}


/************************
 * FUNCION: mostrarVisitante
 * DESCRIPCION: muestra por pantalla los datos de un visitante
 * RETORNO: nada
 ************************/
void mostrarVisitante(struct Visitante *visitante){
    if(visitante == NULL){
        printf("Visitante no encontrado.\n");
        return;
    }
    printf("ID: %d | Nombre: %s | Altura: %d cm | Edad: %d años\n", visitante->id, visitante->nombre, visitante->altura, visitante->edad);
    mostrarEntradasVisitante(visitante);
}


/************************
 * FUNCION: mostrarHorario
 * DESCRIPCION: muestra un horario en formato hh:mm
 * RETORNO: nada
 ************************/
void mostrarHorario(int horario){
    int hora = horario / 100;
    int minutos = horario % 100;

    if (hora < 0 || hora > 23 || minutos < 0 || minutos > 59){
        printf("Horario inválido (%d)\n", horario);
        return;
    }
    printf("%02d:%02d", hora, minutos);
}

/************************
 * FUNCION: mostrarDatosParque
 * DESCRIPCION: muestra los datos generales del parque
 * RETORNO: nada
 ************************/
void mostrarDatosParque(struct Parque *parque){
    if(parque == NULL){
        printf("Parque no encontrado.\n");
        return;
    }
    printf("Nombre del Parque: %s\n", parque->nombre);
    printf("Capacidad Máxima: %d\n", parque->datos->capacidadMax);
    printf("Visitantes Actuales: %d\n", parque->datos->visitantesActuales);
    printf("Visitantes Totales: %d\n", parque->datos->visitantesTotales);
    printf("Total de Entradas: %d\n", parque->datos->totalEntradas);
    printf("Ingresos Totales: %d\n", parque->datos->ingresosTotales);
    printf("Horario: ");
    mostrarHorario(parque->datos->horaInicio);
    printf(" - ");
    mostrarHorario(parque->datos->horaTermino);
    printf("\n");
}

/************************
 * FUNCION: mostrarListaVisitantes
 * DESCRIPCION: muestra todos los visitantes de la lista
 * RETORNO: nada
 ************************/
void mostrarListaVisitantes(struct ListaVisitantes *lista){
    struct NodoVisitante *rec;

    if(lista == NULL || lista->head == NULL || lista->head->sig == NULL){
        printf("No hay visitantes para mostrar.\n");
        return;
    }

    rec = lista->head->sig;
    printf("\nLista de Visitantes:\n");
    while(rec != NULL){
        mostrarVisitante(rec->visitante);
        rec = rec->sig;
    }
}

/************************
 * FUNCION: mostrarAtraccion
 * DESCRIPCION: muestra por pantalla los datos de una atraccion
 * RETORNO: nada
 ************************/
void mostrarAtraccion(struct Atraccion *atraccion){
    if(atraccion == NULL){
        printf("Atracción no encontrada.\n");
        return;
    }
    printf("Código: %d\n", atraccion->codigo);
    printf("Nombre: %s\n", atraccion->nombre);
    printf("Altura Mínima: %d cm\n", atraccion->alturaMin);
    printf("Edad Mínima: %d años\n", atraccion->edadMin);
    printf("Capacidad Máxima: %d personas\n", atraccion->capacidadMax);
    printf("Tiempo de Ciclo: %d minutos\n", atraccion->tiempoCiclo);
    printf("Tiempo Fuera de Servicio: %d minutos\n", atraccion->tiempoFueraDeServicio);
    if((atraccion->admiteFastPass) == 1){
        printf("Admite Fast Pass: Sí\n");
    }else{
        printf("Admite Fast Pass: No\n");
    }
    printf("Estado: %s\n", atraccion->estado);   
}


/************************
 * FUNCION: mostrarHistorialAtraccionesVisitante
 * DESCRIPCION: muestra las atracciones visitadas por un visitante
 * RETORNO: nada
 ************************/
void mostrarHistorialAtraccionesVisitante(struct Visitante *visitante){
    struct NodoAtracciones *actual;

    if(visitante == NULL){
        printf("Visitante no válido.\n");
        return;
    }

    if(visitante->atracciones == NULL){
        printf("El visitante no tiene atracciones visitadas.\n");
        return;
    }

    printf("Historial de atracciones de %s:\n", visitante->nombre);

    actual = visitante->atracciones;

    while(actual != NULL){
        mostrarAtraccion(actual->atraccion);
        printf("-------------------------\n");
        actual = actual->sig;
    }
}

/************************
 * FUNCION: mostrarListaAtracciones
 * DESCRIPCION: muestra todas las atracciones de la lista
 * RETORNO: nada
 ************************/
void mostrarListaAtracciones(struct ListaAtracciones *lista){
    struct NodoAtracciones *rec;

    if(lista == NULL || lista->head == NULL || lista->head->sig == NULL){
        printf("No hay atracciones para mostrar.\n");
        return;
    }

    rec = lista->head->sig;
    printf("\nLista de Atracciones:\n");
    while(rec != NULL){
        mostrarAtraccion(rec->atraccion);
        printf("-------------------------\n");
        rec = rec->sig;
    }
}


/************************
 * FUNCION: mostrarZona
 * DESCRIPCION: muestra los datos principales de una zona
 * RETORNO: nada
 ************************/
void mostrarZona(struct Zona *zona){
    if(zona == NULL){
        printf("Zona no encontrada.\n");
        return;
    }

    printf("ID: %d\n", zona->id);
    printf("Nombre: %s\n", zona->nombre);
    printf("Temática: %s\n", zona->tematica);
    printf("Horario: ");
    mostrarHorario(zona->horaInicio);
    printf(" - ");
    mostrarHorario(zona->horaTermino);
    printf("\n");
    printf("Capacidad Máxima: %d\n", zona->capacidadMax);
    printf("Cantidad de Atracciones: %d\n", zona->atracciones->cantidad);
}


/************************
 * FUNCION: mostrarZonasEnOrden
 * DESCRIPCION: recorre y muestra las zonas del arbol en orden
 * RETORNO: nada
 ************************/
void mostrarZonasEnOrden(struct NodoZona *raiz){
    if(raiz == NULL){
        return;
    }

    mostrarZonasEnOrden(raiz->izq);
    mostrarZona(raiz->zona);
    printf("-----------------------------\n");
    mostrarZonasEnOrden(raiz->der);
}


/************************
 * FUNCION: mostrarZonasPreOrden
 * DESCRIPCION: recorre y muestra las zonas del arbol en preorden
 * RETORNO: nada
 ************************/
void mostrarZonasPreOrden(struct NodoZona *raiz){
    if(raiz == NULL){
        return;
    }

    mostrarZona(raiz->zona);
    printf("-----------------------------\n");
    mostrarZonasPreOrden(raiz->izq);
    mostrarZonasPreOrden(raiz->der);
}


/************************
 * FUNCION: mostrarZonasPostOrden
 * DESCRIPCION: recorre y muestra las zonas del arbol en postorden
 * RETORNO: nada
 ************************/
void mostrarZonasPostOrden(struct NodoZona *raiz){
    if(raiz == NULL){
        return;
    }

    mostrarZonasPostOrden(raiz->izq);
    mostrarZonasPostOrden(raiz->der);
    mostrarZona(raiz->zona);
   printf("-----------------------------\n");

}


/************************
 * FUNCION: mostrarArbolZonas
 * DESCRIPCION: recorre y muestra todas las zonas del arbol con sus atracciones
 * RETORNO: nada
 ************************/
void mostrarArbolZonas(struct NodoZona *raiz){
    if (raiz == NULL)
        return;
    
    mostrarArbolZonas(raiz->izq);
    mostrarZona(raiz->zona); 
    mostrarListaAtracciones(raiz->zona->atracciones);
    mostrarArbolZonas(raiz->der);
}

/************************
 * FUNCION: mostrarZonasConAtracciones
 * DESCRIPCION: muestra cada zona junto con sus atracciones
 * RETORNO: nada
 ************************/
void mostrarZonasConAtracciones(struct NodoZona *raiz){
    if(raiz == NULL){
        return;
    }
    mostrarZonasConAtracciones(raiz->izq);
    printf("\n========== ZONA ==========\n");
    mostrarZona(raiz->zona);
    printf("\nAtracciones de la zona:\n");
    mostrarListaAtracciones(raiz->zona->atracciones);

    mostrarZonasConAtracciones(raiz->der);
}


/************************
 * FUNCION: mostrarAtracDispVisitanteZona
 * DESCRIPCION: muestra las atracciones disponibles para un visitante en una zona
 * RETORNO: nada
 ************************/
void mostrarAtracDispVisitanteZona(struct Zona *zona, struct Visitante *visitante){
    struct NodoAtracciones *actual;

    if(zona == NULL || visitante == NULL || zona->atracciones == NULL || zona->atracciones->head == NULL){
        return;
    }

    actual = zona->atracciones->head->sig;

    while(actual != NULL){
        if(actual->atraccion != NULL){
            if(visitantePuedeSubirAtraccion(visitante, actual->atraccion) && atraccionEstaDisponible(actual->atraccion)){
                mostrarAtraccion(actual->atraccion);
                printf("-----------------------------\n");
            }
        }

        actual = actual->sig;
    }
}

/************************
 * FUNCION: mostrarAtracDispVisitanteParque
 * DESCRIPCION: muestra las atracciones disponibles para un visitante en todo el parque
 * RETORNO: nada
 ************************/
void mostrarAtracDispVisitanteParque(struct NodoZona *raiz, struct Visitante *visitante){
    if(raiz == NULL){
        return;
    }
    mostrarAtracDispVisitanteParque(raiz->izq, visitante);
    if(raiz->zona != NULL){
        printf("\nZona: %s\n", raiz->zona->nombre);
        mostrarAtracDispVisitanteZona(raiz->zona, visitante);
    }
    mostrarAtracDispVisitanteParque(raiz->der, visitante);
}

/* ==================================================================
* FUNCIONES AUXILIARES
* ================================================================== */

/************************
 * FUNCION: contarZonasArbol
 * DESCRIPCION: cuenta la cantidad de zonas en el arbol binario
 * RETORNO: retorna el total de zonas encontradas
 ************************/
int contarZonasArbol(struct NodoZona *raiz){
    if(raiz == NULL){
        return 0;
    }
    return 1 + contarZonasArbol(raiz->izq) + contarZonasArbol(raiz->der);
}

/************************
 * FUNCION: contarAtraccionesParque
 * DESCRIPCION: cuenta la cantidad de atracciones en todas las zonas del parque
 * RETORNO: retorna el total de atracciones encontradas
 ************************/
int contarAtraccionesParque(struct NodoZona *raiz){
    int cantidadActual;

    if(raiz == NULL){
        return 0;
    }

    cantidadActual = 0;
    if(raiz->zona != NULL && raiz->zona->atracciones != NULL){
        cantidadActual = raiz->zona->atracciones->cantidad;
    }
    return cantidadActual + contarAtraccionesParque(raiz->izq) + contarAtraccionesParque(raiz->der);
}

/************************
 * FUNCION: calcularOcupacionZona
 * DESCRIPCION: calcula la cantidad de visitantes ocupando atracciones en una zona
 * RETORNO: retorna el total de ocupantes en la zona
 ************************/
int calcularOcupacionZona(struct Zona *zona){
    struct NodoAtracciones *actual;
    int total;

    if(zona == NULL || zona->atracciones == NULL || zona->atracciones->head == NULL){
        return 0;
    }
    total = 0;
    actual = zona->atracciones->head->sig;

    while(actual != NULL){
        if(actual->atraccion != NULL){
            total = total + actual->atraccion->totalOcupados;
        }
        actual = actual->sig;
    }
    return total;
}


/************************
 * FUNCION: cambiarEstadoAtraccionesDeZona
 * DESCRIPCION: cambia el estado de todas las atracciones de una zona al nuevo valor indicado
 * RETORNO: retorna la cantidad de atracciones cuyo estado fue cambiado
 ************************/
int cambiarEstadoAtraccionesDeZona(struct Zona *zona, char *nuevoEstado){
    struct NodoAtracciones *actual;
    int cantidadCambiada;
    
    if(zona == NULL || zona->atracciones == NULL || zona->atracciones->head == NULL || nuevoEstado == NULL){
        return 0;
    }

    actual = zona->atracciones->head->sig;
    cantidadCambiada = 0;


    while(actual != NULL){
        if(actual->atraccion != NULL){
            if(cambiarEstadoAtraccion(actual->atraccion, nuevoEstado)){
                cantidadCambiada++;
            }
        }
        actual = actual->sig;
    }
    return cantidadCambiada;
}


/* ==================================================================
* FUNCIONES GENERAR ID
* ================================================================== */

/************************
 * FUNCION: generarIdVisitante
 * DESCRIPCION: genera un id unico para un visitante incrementando el contador del parque
 * RETORNO: retorna el id generado o -1 si hubo error
 ************************/
int generarIdVisitante(struct Parque *parque){
    /* validamos para evitar errores */
    if(parque == NULL || parque->visitantes == NULL){
        return -1;
    }
    /* aumentamos el contador de visitantes totales  y asignamos el ID */
    parque->datos->visitantesTotales++;

    return parque->datos->visitantesTotales;
}

/************************
 * FUNCION: generarIdEntrada
 * DESCRIPCION: genera un id unico para una entrada incrementando el contador del parque
 * RETORNO: retorna el id generado o -1 si hubo error
 ************************/
int generarIdEntrada(struct Parque *parque){
    /* validamos para evitar errores */
    if(parque == NULL){
        return -1;
    }
    /* aumentamos el contador de entradas totales y asignamos el ID */
    parque->datos->totalEntradas++;
    return parque->datos->totalEntradas;
}


/************************
 * FUNCION: entradaEsValida
 * DESCRIPCION: revisa si una entrada esta activa y puede ser usada
 * RETORNO: retorna 1 si es valida, 0 si no lo es
 ************************/
int entradaEsValida (struct Entrada *entrada){
    if(entrada == NULL || entrada->estado == NULL){
        return 0;
    }

    if(strcmp(entrada->estado, "activa") == 0 || strcmp(entrada->estado, "Activa") == 0 || strcmp(entrada->estado, "ACTIVA") == 0){
        return 1;
    }
    return 0;
}

/************************
 * FUNCION: usarEntrada
 * DESCRIPCION: marca una entrada activa como utilizada para un visitante
 * RETORNO: retorna 1 si se marco correctamente, 0 si hubo error
 ************************/
int usarEntrada(struct Visitante *visitante, int idEntrada){
    struct NodoEntrada *entradaEncontrada;
    char *nuevoEstado;

    if(visitante == NULL || visitante->entrada == NULL){
        return 0;
    }
    entradaEncontrada = buscarEntradaVisitante(idEntrada, visitante->entrada);
    if(entradaEncontrada == NULL){
        return 0;
    }
    if(entradaEsValida(entradaEncontrada->entrada) == 1){ 
        nuevoEstado = (char *)malloc((strlen("utilizada")+1) * sizeof(char));
        strcpy(nuevoEstado, "utilizada");
        free(entradaEncontrada->entrada->estado);
        entradaEncontrada->entrada->estado = nuevoEstado;
        return 1;
    }
    return 0;
}

/************************
 * FUNCION: anularEntrada
 * DESCRIPCION: marca una entrada activa como anulada para un visitante
 * RETORNO: retorna 1 si se marco correctamente, 0 si hubo error
 ************************/
int anularEntrada(struct Visitante *visitante, int idEntrada){
    struct NodoEntrada *entradaEncontrada = NULL;   /*   tipo correcto: NodoEntrada* en vez de Entrada* */
    char *nuevoEstado;

    if(visitante == NULL || visitante->entrada == NULL){
        return 0;
    }
    entradaEncontrada = buscarEntradaVisitante(idEntrada, visitante->entrada);
    if(entradaEncontrada == NULL || entradaEncontrada->entrada == NULL){  /*   verificamos NULL antes de usar */
        return 0;
    }
    if(entradaEsValida(entradaEncontrada->entrada) == 1){   /*   pasamos el Entrada*, no el NodoEntrada* */
        nuevoEstado = (char *)malloc((strlen("anulada")+1) * sizeof(char));
        strcpy(nuevoEstado, "anulada");
        free(entradaEncontrada->entrada->estado);
        entradaEncontrada->entrada->estado = nuevoEstado;
        return 1;
    }
    return 0;
}

/************************
 * FUNCION: ingresarVisitanteAlParque
 * DESCRIPCION: registra el ingreso de un visitante al parque si cumple condiciones
 * RETORNO: retorna 1 si ingreso correctamente, 0 si hubo error
 ************************/
int ingresarVisitanteAlParque(struct Parque *parque, int idVisitante){
    struct Visitante *visitante;
    struct NodoEntrada *actual;
    int idEntradaAUsar = -1;
    int encontrada = 0;

    if (parque == NULL){
        return 0;
    }

    visitante = buscarVisitantePorId(parque->visitantes, idVisitante);
    if (visitante == NULL){
        return 0;
    }

    if (visitante->dentroParque == 1){
        return 0;
    }

    if (parqueTieneCupo(parque) == 0){
        return 0;
    }

    if (visitante->entrada != NULL){
        actual = visitante->entrada->sig;
        while(actual != NULL && encontrada == 0){ 
            if(actual->entrada != NULL && strcmp(actual->entrada->estado, "activa") == 0){
                idEntradaAUsar = actual->entrada->id;
                encontrada = 1;
            }
            actual = actual->sig;
        }
    }

    if(idEntradaAUsar != -1){
        if(usarEntrada(visitante, idEntradaAUsar) == 1){
            visitante->dentroParque = 1;
            parque->datos->visitantesActuales++;
            return 1;
        }
    }
    return 0;
}


/************************
 * FUNCION: modificarVisitante
 * DESCRIPCION: permite modificar nombre, edad o altura de un visitante
 * RETORNO: retorna 1 si se modifico correctamente, 0 si hubo error
 ************************/
int modificarVisitante(struct Visitante *visitante){
    int opcion;
    char buffer[100];

    if(visitante == NULL){
        return 0;
    }
    do{
        printf("\n MODIFICANDO VISITANTE: %s (ID: %d) \n", visitante->nombre, visitante->id);
        printf("1) Modificar nombre.\n");
        printf("2) Modificar edad.\n");
        printf("3) Modificar altura.\n");
        printf("4) Volver al menu anterior.\n");
        opcion = leerEntero("Ingrese una opción: ");

        switch(opcion){
            case 1:
                printf("Ingrese el nuevo nombre: ");
                scanf(" %[^\n]", buffer);
                free(visitante->nombre);
                visitante->nombre = (char*)malloc((strlen(buffer)+1) * sizeof(char));
                strcpy(visitante->nombre, buffer);
                printf("Nombre modificado exitosamente.\n");
                break;
            case 2:
                visitante->edad = leerEntero("Ingrese la nueva edad: ");
                printf("Edad modificada exitosamente.\n");
                break;
            case 3:
                visitante->altura = leerEntero("Ingrese la nueva altura (en cm): ");
                printf("Altura modificada exitosamente.\n");
                break;
            case 4:
                printf("Volviendo al menu anterior \n");
                break;
            
            default:
                printf("ERROR: opción no válida.\n");
        }
    }while(opcion != 4);

    return 1;
}


/************************
 * FUNCION: validarEstadoEntrada
 * DESCRIPCION: valida que el estado de una entrada corresponda a un valor permitido
 * RETORNO: retorna 1 si es valido, 0 si no lo es
 ************************/
int validarEstadoEntrada(char *estado){
    if(estado == NULL){
        return 0;
    }
    if(strcmp(estado, "activa") == 0 || strcmp(estado, "Activa") == 0 || strcmp(estado, "ACTIVA") == 0 || strcmp(estado, "utilizada") == 0 || strcmp(estado, "Utilizada") == 0 || strcmp(estado, "UTILIZADA") == 0 ||
       strcmp(estado, "anulada") == 0 || strcmp(estado, "Anulada") == 0 || strcmp(estado, "ANULADA") == 0 || strcmp(estado, "vencida") == 0 || strcmp(estado, "Vencida") == 0 || strcmp(estado, "VENCIDA") == 0){
        return 1;
    }
    return 0;
}

/************************
 * FUNCION: tipoEntradaValido
 * DESCRIPCION: valida que el tipo de entrada corresponda a uno permitido por el sistema
 * RETORNO: retorna 1 si es valido, 0 si no lo es
 ************************/
int tipoEntradaValido(char *tipo){
    char tipos[CANT_TIPOS_ENTRADAS][20] = {"general", "infantil", "familiar", "fastpass"};
    
    int i;

    if(tipo == NULL){
        return 0;
    }

    for(i = 0; i < CANT_TIPOS_ENTRADAS; i++){
        if(strcmp(tipo, tipos[i]) == 0){
            return 1;
        }
    }

    return 0;
}


/************************
 * FUNCION: leerVisitante
 * DESCRIPCION: solicita al usuario los datos de un visitante y valida que sean correctos
 * RETORNO: retorna un puntero al visitante creado o NULL si hubo error
 ************************/
struct Visitante *leerVisitante(struct Parque *parque){
    char nombreTemp[100];
    int edadTemp, alturaTemp, idNuevo;
    if(parque == NULL){
        return NULL;
    }

    printf("\n Registro de Nuevo Visitante \n");
    printf("Nombre: ");
    scanf(" %[^\n]", nombreTemp);

    printf("Edad: ");
    scanf("%d", &edadTemp);

    printf("Altura (en cm): ");
    scanf("%d", &alturaTemp);
    idNuevo = generarIdVisitante(parque);
    return crearVisitante(idNuevo, nombreTemp, alturaTemp, edadTemp);
}

/************************
 * FUNCION: leerEntrada
 * DESCRIPCION: solicita al usuario los datos de una entrada y valida que sean correctos
 * RETORNO: retorna un puntero a la entrada creada o NULL si hubo error
 ************************/
struct Entrada *leerEntrada(struct Parque *parque){
    char tipoTemp[50];
    int valorTemp, idNuevo;
    char estadoInicial[] = "activa";
    if(parque == NULL){
        return NULL;
    }

    printf("\n Venta de Nueva Entrada \n");
    do{
        printf("Tipo de Entrada (general, infantil, familiar, fastpass): ");
        scanf(" %[^\n]", tipoTemp);
        if(tipoEntradaValido(tipoTemp) == 0){
            printf("ERROR: Tipo de entrada no válido. Intente nuevamente.\n");
        }
    }while(tipoEntradaValido(tipoTemp) == 0);
    
    printf("Valor de la Entrada ($): ");
    scanf("%d", &valorTemp);
    
    idNuevo = generarIdEntrada(parque);
    return crearEntrada(idNuevo, valorTemp, tipoTemp, estadoInicial);
}


/************************
 * FUNCION: agregarVisitanteAfila
 * DESCRIPCION: agrega un visitante a la fila de espera manteniendo enlaces internos
 * RETORNO: nada
 ************************/
void agregarVisitanteAfila(struct ListaEspera *lista, struct Visitante *visitante){
    struct NodoFila *nuevoNodo = NULL;

    if(lista == NULL || visitante == NULL){
        return;
    }
    
    nuevoNodo = crearNodoFila(visitante);
    
    if(lista->inicio == NULL){
        lista->inicio = nuevoNodo;
        lista->final = nuevoNodo;
    }else{
        nuevoNodo->ant = lista->final;
        lista->final->sig = nuevoNodo;
        lista->final = nuevoNodo;
    }
    lista->cantidad++;
}

/************************
 * FUNCION: sacarVisitanteDeFila
 * DESCRIPCION: quita el primer visitante de la fila de espera y ajusta referencias
 * RETORNO: retorna un puntero al visitante quitado o NULL si no existe
 ************************/
struct Visitante *sacarVisitanteDeFila(struct ListaEspera *lista){
    struct NodoFila *nodoQuitado = NULL;
    struct Visitante *visitanteQuitado = NULL;

    if(lista == NULL || lista->inicio == NULL){
        return NULL;
    }
    nodoQuitado = lista->inicio;
    visitanteQuitado = nodoQuitado->visitante;
    lista->inicio = nodoQuitado->sig;
    if(lista->inicio == NULL){
        lista->final = NULL;
    }else{
        lista->inicio->ant = NULL;
    }
    free(nodoQuitado);
    lista->cantidad--;
    return visitanteQuitado;
}

/************************
 * FUNCION: listarFilaEspera
 * DESCRIPCION: muestra por pantalla todos los visitantes en la fila de espera
 * RETORNO: nada
 ************************/
void listarFilaEspera(struct ListaEspera *lista) {
    struct NodoFila *rec = NULL;

    if(lista == NULL || lista->inicio == NULL){
        printf("No hay visitantes en la fila de espera.\n");
        return;
    }
    rec = lista->inicio;
    printf("\nFila de Espera:\n");
    while(rec != NULL){
        mostrarVisitante(rec->visitante);
        rec = rec->sig;
    }
}

/************************
 * FUNCION: calcularTiempoEspera
 * DESCRIPCION: calcula el tiempo estimado de espera para una atraccion segun su fila y capacidad
 * RETORNO: retorna el tiempo en minutos o -1 si hubo error
 ************************/
int calcularTiempoEspera(struct Atraccion *atraccion){
    int cantFila;
    int capacidad;
    int ciclosNecesarios;

    if(atraccion == NULL){
        return -1;
    } 
    if(atraccion->estado != NULL && (strcmp(atraccion->estado, "operativa") == 0 || strcmp(atraccion->estado, "Operativa") == 0 || strcmp(atraccion->estado, "OPERATIVA") == 0)){
        cantFila = atraccion->filaEspera->cantidad;
        capacidad = atraccion->capacidadMax;
        
        if(capacidad <= 0){
            return 0; 
        } 
        ciclosNecesarios = (cantFila + capacidad - 1) / capacidad;
        return ciclosNecesarios * atraccion->tiempoCiclo;
    }
    return atraccion->tiempoFueraDeServicio;
}


/************************
 * FUNCION: atenderCicloAtraccion
 * DESCRIPCION: ejecuta un ciclo de atencion de la atraccion moviendo visitantes desde la fila
 * RETORNO: retorna 1 si el ciclo se ejecuto correctamente, 0 si hubo error
 ************************/
int atenderCicloAtraccion(struct Atraccion *atraccion){
    int i;
    struct Visitante *visitanteEnFila;

    if(atraccion == NULL){
        return 0;
    }
    if(atraccion->estado != NULL && (strcmp(atraccion->estado, "operativa") == 0 || strcmp(atraccion->estado, "Operativa") == 0 || strcmp(atraccion->estado, "OPERATIVA") == 0)){
        
        for(i=0; i < atraccion->totalOcupados; i++){
            struct Visitante *visitante = atraccion->ocupantes[i];
            if(visitante != NULL) {
                agregarAtraccionVisitada(visitante, atraccion);
            }
            atraccion->ocupantes[i] = NULL;
        }
        atraccion->totalOcupados = 0;
        while(atraccion->filaEspera->cantidad > 0 && atraccion->totalOcupados < atraccion->capacidadMax){
            visitanteEnFila = sacarVisitanteDeFila(atraccion->filaEspera);
            if(visitanteEnFila != NULL){
                atraccion->ocupantes[atraccion->totalOcupados] = visitanteEnFila;
                atraccion->totalOcupados++;
            }
        }
        return 1;
    }
    return 0;
}

/************************
 * FUNCION: vaciarFilaEspera
 * DESCRIPCION: vacia la fila de espera liberando todos sus nodos
 * RETORNO: nada
 ************************/
void vaciarFilaEspera(struct ListaEspera *lista){
    struct NodoFila *rec = NULL;
    struct NodoFila *temp = NULL;

    if(lista == NULL){
        return;
    }
    rec = lista->inicio;
    while(rec != NULL){
        temp = rec;
        rec = rec->sig;
        free(temp);
    }
    lista->inicio = NULL;
    lista->final = NULL;
    lista->cantidad = 0;
}

/* ====  reportes  ===== */

/************************
 * FUNCION: mostrarIngresosTotales
 * DESCRIPCION: muestra los ingresos totales del parque
 * RETORNO: nada
 ************************/
void mostrarIngresosTotales(struct Parque *parque){
    if(parque == NULL){
        printf("Parque no encontrado.\n");
        return;
    }
    printf("Ingresos Totales del Parque: %d\n", parque->datos->ingresosTotales);
}

/************************
 * FUNCION: mostrarResumenParque
 * DESCRIPCION: muestra un resumen general del parque con visitantes y entradas
 * RETORNO: nada
 ************************/
void mostrarResumenParque(struct Parque *parque){
    if(parque == NULL){
        printf("Parque no encontrado.\n");
        return;
    }
    printf("Resumen del Parque %s:\n", parque->nombre);
    printf("Visitantes Actuales: %d\n", parque->datos->visitantesActuales);
    printf("Visitantes Totales: %d\n", parque->datos->visitantesTotales);
    printf("Total de Entradas Vendidas: %d\n", parque->datos->totalEntradas); 
    printf("Ingresos Totales: %d\n", parque->datos->ingresosTotales);
}

/************************
 * FUNCION: mostrarCantidadVisitantes
 * DESCRIPCION: muestra la cantidad de visitantes actuales en el parque
 * RETORNO: nada
 ************************/
void mostrarCantidadVisitantes(struct Parque *parque){
    if(parque == NULL){
        printf("Parque no encontrado.\n");
        return;
    }
    printf("Cantidad de Visitantes Actuales en el Parque: %d\n", parque->datos->visitantesActuales);
}

/************************
 * FUNCION: mostrarVisitantesDentroParque
 * DESCRIPCION: muestra los visitantes que se encuentran dentro del parque
 * RETORNO: nada
 ************************/
void mostrarVisitantesDentroParque(struct Parque *parque){
    struct NodoVisitante *rec = NULL;

    if(parque == NULL){
        printf("Parque no encontrado.\n");
        return;
    }

    if(parque->visitantes == NULL || parque->visitantes->head == NULL){ 
        printf("No hay visitantes registrados.\n");
        return;
    }

    printf("Visitantes dentro del parque %s:\n", parque->nombre);
    rec = parque->visitantes->head->sig; 
    while(rec != NULL){
        if(rec->visitante != NULL && rec->visitante->dentroParque == 1){
            mostrarVisitante(rec->visitante);
        }
        rec = rec->sig;
    }
}

/* ====================================================================================== */

/************************
 * FUNCION: recolectarAtraccionesABB
 * DESCRIPCION: recorre el ABB de zonas en orden e inserta cada atraccion en el arreglo temporal recibido como parametro
 * RETORNO: nada
 ************************/
void recolectarAtraccionesABB(struct NodoZona *nodoActual, struct Atraccion **arregloAtracciones, int *indiceActual){
    struct NodoAtracciones *nodoAtraccion;

    if(nodoActual == NULL){
        return;
    }

    /* Recorrido in-order: izquierda primero */
    recolectarAtraccionesABB(nodoActual->izq, arregloAtracciones, indiceActual);

    /* Agregar cada atraccion de la zona actual al arreglo */
    if(nodoActual->zona != NULL && nodoActual->zona->atracciones != NULL){
        nodoAtraccion = nodoActual->zona->atracciones->head->sig;
        while(nodoAtraccion != NULL){
            if(nodoAtraccion->atraccion != NULL){
                arregloAtracciones[*indiceActual] = nodoAtraccion->atraccion;
                (*indiceActual)++;
            }
            nodoAtraccion = nodoAtraccion->sig;
        }
    }

    /* Luego la derecha */
    recolectarAtraccionesABB(nodoActual->der, arregloAtracciones, indiceActual);
}


/************************
 * FUNCION: selectionSortAtracciones
 * DESCRIPCION: ordena el arreglo de atracciones de mayor a menor segun la cantidad de visitantes en fila de espera (Selection Sort)
 * RETORNO: nada
 ************************/
void selectionSortAtracciones(struct Atraccion **arregloAtracciones, int totalAtracciones){
    struct Atraccion *atraccionTemporal;
    int indiceMayorFila;
    int i;
    int j;

    for(i = 0; i < totalAtracciones - 1; i++){
        indiceMayorFila = i;

        /* Buscar la atraccion con mayor fila desde i+1 hasta el final */
        for(j = i + 1; j < totalAtracciones; j++){
            if(arregloAtracciones[j]->filaEspera->cantidad > arregloAtracciones[indiceMayorFila]->filaEspera->cantidad){
                indiceMayorFila = j;
            }
        }

        /* Intercambiar solo si se encontro una con mayor fila */
        if(indiceMayorFila != i){
            atraccionTemporal = arregloAtracciones[i];
            arregloAtracciones[i] = arregloAtracciones[indiceMayorFila];
            arregloAtracciones[indiceMayorFila] = atraccionTemporal;
        }
    }
}


/************************
 * FUNCION: mostrarAtraccionesPorFila
 * DESCRIPCION: recolecta todas las atracciones del parque, las ordena por fila de espera de mayor a menor y muestra el ranking
 * RETORNO: nada
 ************************/
void mostrarAtraccionesPorFila(struct Parque *parque){
    struct Atraccion **arregloAtracciones;
    int totalAtracciones;
    int indiceActual;
    int i;

    if(parque == NULL || parque->raizZonas == NULL){
        printf("El parque no tiene zonas registradas.\n");
        return;
    }

    totalAtracciones = contarAtraccionesParque(parque->raizZonas);

    if(totalAtracciones == 0){
        printf("No hay atracciones registradas en el parque.\n");
        return;
    }

    /* Reservar memoria para el arreglo temporal de punteros */
    arregloAtracciones = (struct Atraccion **)malloc(totalAtracciones * sizeof(struct Atraccion *));
    if(arregloAtracciones == NULL){
        printf("Error al reservar memoria para el ranking.\n");
        return;
    }

    /* Llenar el arreglo recorriendo el ABB en orden */
    indiceActual = 0;
    recolectarAtraccionesABB(parque->raizZonas, arregloAtracciones, &indiceActual);

    /* Ordenar el arreglo por fila de espera */
    selectionSortAtracciones(arregloAtracciones, totalAtracciones);

    /* Mostrar el ranking resultante */
    printf("\n==============================\n");
    printf("  RANKING POR FILA DE ESPERA  \n");
    printf("==============================\n");
    for(i = 0; i < totalAtracciones; i++){
        printf("%d) %-30s Fila: %d visitantes\n",
               i + 1,
               arregloAtracciones[i]->nombre,
               arregloAtracciones[i]->filaEspera->cantidad);
    }
    printf("==============================\n");

    /* Liberar el arreglo temporal */
    free(arregloAtracciones);
}

/************************
 * FUNCION: cargarDatosPrueba
 * DESCRIPCION: carga datos de prueba en el parque para validacion y demostracion
 * RETORNO: nada
 ************************/
void cargarDatosPrueba(struct Parque *parque){
    struct Zona *zona1, *zona2;
    struct Atraccion *atraccion1, *atraccion2, *atraccion3;
    struct Visitante *visitante1, *visitante2, *visitante3;
    struct Entrada *entrada1, *entrada2, *entrada3;
    int idZona1, idZona2;
    int codAtr1, codAtr2, codAtr3;


    if(parque == NULL){
        return;
    } 
    printf("\n\nCargando datos de prueba...\n");

    idZona1 = generarIdZona(parque);
    zona1 = crearZona(idZona1, "Zona Aventura", "Aventura", 900, 2000, 100);
    agregarZonaAParque(parque, zona1);

    idZona2 = generarIdZona(parque);
    zona2 = crearZona(idZona2, "Zona Familiar", "Familiar", 900, 2000, 150);
    agregarZonaAParque(parque, zona2);

    codAtr1 = generarCodigoAtraccion();
    atraccion1 = crearAtraccion(codAtr1, "Montana Rusa", 140, 12, 20, 5, 30, 1, "operativa");
    agregarAtraccionAZona(zona1, atraccion1);

    codAtr2 = generarCodigoAtraccion();
    atraccion2 = crearAtraccion(codAtr2, "Casa del Terror", 120, 10, 15, 8, 20, 0, "operativa");
    agregarAtraccionAZona(zona1, atraccion2);

    codAtr3 = generarCodigoAtraccion();
    atraccion3 = crearAtraccion(codAtr3, "Carrusel", 0, 0, 30, 3, 10, 0, "operativa");
    agregarAtraccionAZona(zona2, atraccion3);

    visitante1 = crearVisitante(generarIdVisitante(parque), "Juan Perez", 175, 25);
    agregarVisitanteALista(parque->visitantes, visitante1);

    visitante2 = crearVisitante(generarIdVisitante(parque), "Maria Lopez", 160, 30);
    agregarVisitanteALista(parque->visitantes, visitante2);

    visitante3 = crearVisitante(generarIdVisitante(parque), "Pedro Nino", 110, 8);
    agregarVisitanteALista(parque->visitantes, visitante3);

    entrada1 = crearEntrada(generarIdEntrada(parque), 15000, "general", "activa");
    agregarEntrada(visitante1, entrada1);
    parque->datos->ingresosTotales += entrada1->valor;

    entrada2 = crearEntrada(generarIdEntrada(parque), 15000, "general", "activa");
    agregarEntrada(visitante2, entrada2);
    parque->datos->ingresosTotales += entrada2->valor;

    entrada3 = crearEntrada(generarIdEntrada(parque), 8000, "infantil", "activa");
    agregarEntrada(visitante3, entrada3);

    parque->datos->ingresosTotales += entrada3->valor;

    printf("Datos de prueba cargados con exito:\n");
    printf("- 2 zonas (IDs: %d, %d)\n", idZona1, idZona2);
    printf("- 3 atracciones (Codigos: %d, %d, %d)\n", codAtr1, codAtr2, codAtr3);
    printf("- 3 visitantes con entradas validas\n\n");
}

/* ====================================================================================== */


/************************
 * FUNCION: menuFilas
 * DESCRIPCION: presenta un menu para gestionar las filas de espera de las atracciones
 * RETORNO: nada
 ************************/
void menuFilas(struct Parque *parque){
    int opcion, codigoAtraccion, idVisitante;
    struct Atraccion *atraccion = NULL;
    struct Visitante *visitante = NULL;

    do{
        printf("\n==============================\n");
        printf("   GESTION DE FILAS DE ESPERA \n");
        printf("==============================\n");
        printf("1) Agregar visitante a fila de atraccion.\n");
        printf("2) Atender ciclo de atraccion.\n");
        printf("3) Ver fila de atraccion.\n");
        printf("4) Vaciar fila de atraccion.\n");
        printf("0) Volver.\n");
        printf("==============================\n");
        opcion = leerEntero("Ingrese una opcion: ");

        switch(opcion){
            case 1:
                codigoAtraccion = leerEntero("Ingrese codigo de atraccion: ");
                idVisitante = leerEntero("Ingrese ID del visitante: ");
                atraccion = buscarAtraccionEnParque(parque->raizZonas, codigoAtraccion);
                visitante = buscarVisitantePorId(parque->visitantes, idVisitante);
                if(atraccion == NULL){
                    printf("Atraccion no encontrada.\n");
                    break;
                }
                if(visitante == NULL){
                    printf("Visitante no encontrado.\n");
                    break;
                }
                if (visitante->dentroParque == 0) {
                    printf("El visitante no ha ingresado al parque.\n");
                    break;
                }
                if(!visitantePuedeSubirAtraccion(visitante, atraccion)){
                    printf("El visitante no cumple los requisitos.\n");
                    break;
                }
                agregarVisitanteAfila(atraccion->filaEspera, visitante);
                printf("Visitante agregado a la fila. Tiempo de espera estimado: %d min.\n", calcularTiempoEspera(atraccion));
                break;
            case 2:
                codigoAtraccion = leerEntero("Ingrese codigo de atraccion: ");
                atraccion = buscarAtraccionEnParque(parque->raizZonas, codigoAtraccion);
                if(atraccion == NULL){
                    printf("Atraccion no encontrada.\n");
                    break;
                }
                if(atenderCicloAtraccion(atraccion)){
                    printf("Ciclo atendido correctamente.\n");
                }else{
                    printf("La atraccion no esta operativa.\n");
                }
                break;
            case 3:
                codigoAtraccion = leerEntero("Ingrese codigo de atraccion: ");
                atraccion = buscarAtraccionEnParque(parque->raizZonas, codigoAtraccion);
                if(atraccion == NULL){
                    printf("Atraccion no encontrada.\n");
                    break;
                }
                listarFilaEspera(atraccion->filaEspera);
                printf("Tiempo de espera estimado: %d min.\n", calcularTiempoEspera(atraccion));
                break;
            case 4:
                codigoAtraccion = leerEntero("Ingrese codigo de atraccion: ");
                atraccion = buscarAtraccionEnParque(parque->raizZonas, codigoAtraccion);
                if(atraccion == NULL){
                    printf("Atraccion no encontrada.\n");
                    break;
                }
                vaciarFilaEspera(atraccion->filaEspera);
                printf("Fila vaciada.\n");
                break;
            case 0:
                printf("Volviendo al menu principal...\n");
                break;
            default:
                printf("\n** Opcion invalida. **\n");
        }
    }while(opcion != 0);
}


/************************
 * FUNCION: menuReportes
 * DESCRIPCION: presenta un menu para mostrar reportes generales del parque
 * RETORNO: nada
 ************************/
void menuReportes(struct Parque *parque){
    int opcion;

    do{
        printf("\n==============================\n");
        printf("      REPORTES DEL PARQUE     \n");
        printf("==============================\n");
        printf("1) Resumen del parque.\n");
        printf("2) Ingresos totales.\n");
        printf("3) Cantidad de visitantes actuales.\n");
        printf("4) Visitantes dentro del parque.\n");
        printf("5) Ranking de atracciones por fila de espera.\n");
        printf("0) Volver.\n");
        printf("==============================\n");
        opcion = leerEntero("Ingrese una opcion: ");
        
        switch(opcion){
            case 1:
                printf("\n");
                mostrarResumenParque(parque);
                break;
            case 2:
                printf("\n");
                mostrarIngresosTotales(parque);
                break;
            case 3:
                printf("\n");
                mostrarCantidadVisitantes(parque);
                break;
            case 4:
                printf("\n");
                mostrarVisitantesDentroParque(parque);
                break;
            case 5:
                printf("\n");
                mostrarAtraccionesPorFila(parque);
                break;
            case 0:
                printf("Volviendo al menu principal...\n");
                break;
            default:
                printf("\n** Opcion invalida. **\n");
        }
    }while(opcion != 0);
}

/************************
 * FUNCION: menuZonas
 * DESCRIPCION: presenta un menu para gestionar las zonas del parque
 * RETORNO: nada
 ************************/
void menuZonas(struct Parque *parque){
    int opcion, id, horaInicio, horaTermino, nuevaCapacidad;
    char nombre[50], nuevoNombre[50], nuevaTematica[50];
    struct Zona *zona = NULL;

    do{
        printf("\n==============================\n");
        printf("      GESTION DE ZONAS        \n");
        printf("==============================\n");
        printf("1) Agregar zona.\n");
        printf("2) Buscar zona por ID.\n");
        printf("3) Buscar zona por nombre.\n");
        printf("4) Modificar zona.\n");
        printf("5) Eliminar zona.\n");
        printf("6) Listar zonas.\n");
        printf("0) Volver.\n");
        printf("==============================\n");
        opcion = leerEntero("Ingrese una opcion: ");


        switch(opcion){
            case 1:
                leerYAgregarZonaAParque(parque);
                break;
            case 2:
                id = leerEntero("\nIngrese ID de zona: ");
                zona = buscarZonaPorId(parque->raizZonas, id);
                if(zona == NULL){
                    printf("\nZona no encontrada.\n");
                    break;
                }
                printf("\n");
                mostrarZona(zona);
                break;
            case 3:
                leerTexto("\nIngrese nombre de zona: ", nombre);
                zona = buscarZonaPorNombre(parque->raizZonas, nombre);
                if(zona == NULL){
                    printf("\nZona no encontrada.\n");
                    break;
                }
                printf("\n");
                mostrarZona(zona);
                break;
            case 4:
                id = leerEntero("\nIngrese ID de zona a modificar: ");
                zona = buscarZonaPorId(parque->raizZonas, id);
                if(zona == NULL){
                    printf("\nZona no encontrada.\n");
                    break;
                }
                leerTexto("Nuevo nombre: ", nuevoNombre);
                leerTexto("Nueva tematica: ", nuevaTematica);
                horaInicio  = leerHora("Nueva hora de inicio (ej: 0900): ");
                horaTermino = leerHora("Nueva hora de termino (ej: 2000): ");
                nuevaCapacidad = leerEntero("Nueva capacidad maxima: ");
                if(cambiarDatosZona(zona, nuevoNombre, nuevaTematica, horaInicio, horaTermino, nuevaCapacidad)){
                    printf("\nZona modificada.\n");
                }else{
                    printf("\nDatos invalidos. Zona no modificada.\n");
                }
                break;
            case 5:
                id = leerEntero("\nIngrese ID de zona a eliminar: ");
                if(eliminarZonaDeArbol(parque, id)){
                    printf("\nZona eliminada.\n");
                }else{
                    printf("\nZona no encontrada.\n");
                }
                break;
            case 6:
                printf("\n-----------------------------\n");
                mostrarZonasEnOrden(parque->raizZonas);
                break;
            case 0:
                printf("Volviendo al menu principal...\n");
                break;
            default:
                printf("\n** Opcion invalida. **\n");
        }
    }while(opcion != 0);
}


/************************
 * FUNCION: menuAtracciones
 * DESCRIPCION: presenta un menu para gestionar las atracciones del parque
 * RETORNO: nada
 ************************/
void menuAtracciones(struct Parque *parque){
    int opcion, idZona, codigo;
    int nuevaAltura, nuevaEdad, nuevaCap, nuevoCiclo, nuevoFDS, nuevoFP;
    char nuevoNombre[50], nuevoEstado[30], nombreBuscado[50];
    struct Zona *zona = NULL;
    struct Atraccion *atraccion = NULL;


    do{
        printf("\n==============================\n");
        printf("   GESTION DE ATRACCIONES     \n");
        printf("==============================\n");
        printf("1) Agregar atraccion a zona.\n");
        printf("2) Buscar atraccion por codigo.\n");
        printf("3) Buscar atraccion por nombre.\n");
        printf("4) Modificar atraccion.\n");
        printf("5) Eliminar atraccion.\n");
        printf("6) Listar atracciones de una zona.\n");
        printf("7) Listar todas las atracciones.\n");
        printf("0) Volver.\n");
        printf("==============================\n");
        opcion = leerEntero("Ingrese una opcion: ");
    
        switch(opcion){
            case 1:
                leerYAgregarAtraccionAZona(parque);
                break;
            case 2:
                codigo = leerEntero("\nIngrese codigo de atraccion: ");
                atraccion = buscarAtraccionEnParque(parque->raizZonas, codigo);
                if(atraccion == NULL){
                    printf("Atraccion no encontrada.\n");
                    break;
                }
                printf("\n");
                mostrarAtraccion(atraccion);
                printf("-------------------------\n");
                break;
            case 3:
                leerTexto("\nIngrese nombre de atraccion: ", nombreBuscado);
                atraccion = buscarAtraccionPorNombreEnParque(parque->raizZonas, nombreBuscado);
                if(atraccion == NULL){
                    printf("Atraccion no encontrada.\n");
                    break;
                }
                printf("\n");
                mostrarAtraccion(atraccion);
                printf("-------------------------\n");
                break;
            case 4:
                codigo = leerEntero("\nIngrese codigo de atraccion a modificar: ");
                atraccion = buscarAtraccionEnParque(parque->raizZonas, codigo);
                if(atraccion == NULL){
                    printf("Atraccion no encontrada.\n");
                    break;
                }
                printf("Nuevo nombre: ");
                scanf(" %49[^\n]", nuevoNombre);
                nuevaAltura = leerEntero("Nueva altura minima: ");
                nuevaEdad = leerEntero("Nueva edad minima: ");
                nuevaCap = leerEntero("Nueva capacidad maxima: ");
                nuevoCiclo = leerEntero("Nuevo tiempo de ciclo: ");
                nuevoFDS = leerEntero("Nuevo tiempo fuera de servicio: ");
                nuevoFP = leerEntero("Admite FastPass (1/0): ");
                printf("Nuevo estado: ");
                scanf(" %29[^\n]", nuevoEstado);
                if(cambiarDatosAtraccion(atraccion, nuevoNombre, nuevaAltura, nuevaEdad, nuevaCap, nuevoCiclo, nuevoFDS, nuevoFP, nuevoEstado)){
                    printf("Atraccion modificada.\n");
                }else{
                    printf("Error al modificar atraccion.\n");
                }
                break;
            case 5:
                codigo = leerEntero("\nIngrese codigo de atraccion a eliminar: ");
                if(eliminarAtraccionDeParque(parque->raizZonas, codigo)){
                    printf("Atraccion eliminada.\n");
                }else{
                    printf("Atraccion no encontrada.\n");
                }
                break;
            case 6:
                idZona = leerEntero("\nIngrese ID de zona: ");
                zona = buscarZonaPorId(parque->raizZonas, idZona);
                if(zona == NULL){
                    printf("Zona no encontrada.\n");
                    break;
                }
                printf("\n");
                mostrarZona(zona);
                mostrarListaAtracciones(zona->atracciones);
                break;
            case 7:
                mostrarZonasConAtracciones(parque->raizZonas);
                break;
            case 0:
                printf("Volviendo al menu principal...\n");
                break;
            default:
                printf("\n** Opcion invalida. **\n");
        }
    }while(opcion != 0);
}




/************************
 * FUNCION: menuVisitantes
 * DESCRIPCION: presenta un menu para gestionar los visitantes del parque
 * RETORNO: nada
 ************************/
void menuVisitantes(struct Parque *parque){
    int opcion, id, exito;
    struct Visitante *visitante = NULL;

    do{
        printf("\n==============================\n");
        printf("    GESTION DE VISITANTES     \n");
        printf("==============================\n");
        printf("1) Registrar visitante.\n");
        printf("2) Buscar visitante.\n");
        printf("3) Modificar visitante.\n");
        printf("4) Eliminar visitante.\n");
        printf("5) Listar visitantes.\n");
        printf("6) Ingresar visitante al parque.\n");
        printf("7) Retirar visitante del parque.\n");
        printf("8) Ver historial de atracciones.\n");
        printf("9) Buscar visitante por ID (busqueda binaria).\n");
        printf("0) Volver.\n");
        printf("==============================\n");
        opcion = leerEntero("Ingrese una opcion: ");

        switch(opcion){
            case 1:
                visitante = leerVisitante(parque);
                if(visitante == NULL){
                    printf("Error al registrar visitante.\n");
                    break;
                }
                agregarVisitanteALista(parque->visitantes, visitante);
                printf("Visitante registrado con ID %d.\n", visitante->id);
                break;
            case 2:
                id = leerEntero("Ingrese ID del visitante: ");
                visitante = buscarVisitantePorId(parque->visitantes, id);
                if(visitante == NULL){
                    printf("Visitante no encontrado.\n");
                    break;
                }
                mostrarVisitante(visitante);
                break;
            case 3:
                id = leerEntero("Ingrese ID del visitante: ");
                visitante = buscarVisitantePorId(parque->visitantes, id);
                if(visitante == NULL){
                    printf("Visitante no encontrado.\n");
                    break;
                }
                modificarVisitante(visitante);
                break;
            case 4:
                id = leerEntero("Ingrese ID del visitante: ");
                visitante = buscarVisitantePorId(parque->visitantes, id);
                
                if (visitante == NULL) {
                    printf("Visitante no encontrado.\n");
                    break;
                }
                
                if (visitante->dentroParque == 1) {
                    parque->datos->visitantesActuales--;
                }
                
                exito = eliminarVisitanteDeLista(parque->visitantes, id);
                
                if(!exito){
                    printf("Visitante no encontrado.\n");
                }else{
                    printf("Visitante eliminado.\n");
                }
                break;
            case 5:
                mostrarListaVisitantes(parque->visitantes);
                break;
            case 6:
                id = leerEntero("Ingrese ID del visitante: ");
                if(ingresarVisitanteAlParque(parque, id)){
                    printf("Visitante ingresado al parque.\n");
                }else{
                    printf("No se pudo ingresar al visitante.\n");
                }
                break;
            case 7:
                id = leerEntero("Ingrese ID del visitante: ");
                visitante = buscarVisitantePorId(parque->visitantes, id);
                if(visitante == NULL){
                    printf("Visitante no encontrado.\n");
                    break;
                }
                if(visitante->dentroParque == 0){
                    printf("El visitante no esta en el parque.\n");
                    break;
                }
                visitante->dentroParque = 0;
                parque->datos->visitantesActuales--;
                printf("Visitante %s salio del parque.\n", visitante->nombre);
                break;
            case 8:
                id = leerEntero("Ingrese ID del visitante: ");
                visitante = buscarVisitantePorId(parque->visitantes, id);
                if(visitante == NULL){
                    printf("Visitante no encontrado.\n");
                    break;
                }
                mostrarHistorialAtraccionesVisitante(visitante);
                break;
            case 9:
                id = leerEntero("Ingrese ID del visitante: ");
                visitante = buscarVisitantePorIdBinaria(parque->visitantes, id);
                if(visitante == NULL){
                    printf("Visitante no encontrado.\n");
                    break;
                }
                mostrarVisitante(visitante);
                break;
            case 0:
                printf("Volviendo al menu principal...\n");
                break;
            default:
                printf("\n** Opcion invalida. **\n");
        }
    }while(opcion != 0);
}



/************************
 * FUNCION: menuEntradas
 * DESCRIPCION: presenta un menu para gestionar las entradas de los visitantes
 * RETORNO: nada
 ************************/
void menuEntradas(struct Parque *parque){
    struct Visitante *visitante = NULL;
    struct Entrada *entrada = NULL;
    int opcion, idVisitante, idEntrada;
    char nuevoEstado[50];


    do{
        printf("\n==============================\n");
        printf("     GESTION ENTRADAS      \n");
        printf("==============================\n");
        printf("1) Crear entrada a visitante.\n");
        printf("2) Validar entrada.\n");
        printf("3) Anular entrada.\n");
        printf("4) Listar entradas de visitante.\n");
        printf("5) Cambiar estado de entrada.\n");
        printf("0) Volver.\n");
        printf("==============================\n");
        opcion = leerEntero("Ingrese una opcion: ");

        switch(opcion){
            case 1:
                idVisitante = leerEntero("\nID del visitante: ");
                visitante = buscarVisitantePorId(parque->visitantes, idVisitante);
                if(visitante == NULL){
                    printf("Visitante no encontrado.\n");
                    break;
                }
                entrada = leerEntrada(parque);
                if(entrada == NULL){
                    printf("Error al crear entrada.\n");
                    break;
                }
                agregarEntrada(visitante, entrada);
                parque->datos->ingresosTotales += entrada->valor;
                printf("Entrada creada con ID %d.\n", entrada->id);
                break;
            case 2:
                idVisitante = leerEntero("\nID del visitante: ");
                visitante = buscarVisitantePorId(parque->visitantes, idVisitante);
                if(visitante == NULL){
                    printf("Visitante no encontrado.\n");
                    break;
                }
                if(visitanteTieneEntradaValida(visitante)){
                    printf("El visitante tiene entrada valida.\n");
                }else{
                    printf("El visitante no tiene entrada valida.\n");
                }
                break;
            case 3:
                idVisitante = leerEntero("\nID del visitante: ");
                idEntrada = leerEntero("ID de la entrada: ");
                visitante = buscarVisitantePorId(parque->visitantes, idVisitante);
                if(visitante == NULL){
                    printf("Visitante no encontrado.\n");
                    break;
                }
                if(anularEntrada(visitante, idEntrada)){
                    printf("Entrada anulada.\n");
                }else{
                    printf("No se pudo anular la entrada.\n");
                }
                break;
            case 4:
                idVisitante = leerEntero("\nID del visitante: ");
                visitante = buscarVisitantePorId(parque->visitantes, idVisitante);
                if(visitante == NULL){
                    printf("Visitante no encontrado.\n");
                    break;
                }
                mostrarEntradasVisitante(visitante);
                break;
            case 5:
                idVisitante = leerEntero("\nID del visitante: ");
                idEntrada = leerEntero("ID de la entrada: ");
            
                visitante = buscarVisitantePorId(parque->visitantes, idVisitante);
                if(visitante == NULL){
                    printf("Visitante no encontrado.\n");
                    break;
                }
            
                leerTexto("Nuevo estado (activa, utilizada, anulada, vencida): ", nuevoEstado);
            
                if(cambiarEstadoEntrada(visitante, idEntrada, nuevoEstado)){
                    printf("Estado de entrada actualizado correctamente.\n");
                }else{
                    printf("No se pudo cambiar el estado de la entrada.\n");
                }
                break;    
            case 0:
                printf("Volviendo al menu principal...\n");
                break;
            default:
                printf("\n** Opcion invalida. **\n");
        }
    }while(opcion != 0);
}


/************************
 * FUNCION: menuParque
 * DESCRIPCION: presenta el menu principal de gestion de DatosParque
 * RETORNO: nada
 ************************/
void menuParque(struct Parque **parque){
    int opcion;
    int nuevaCapacidad;
    int horaInicio, horaTermino;
    char nuevoNombre[100];
    char nombreParque[100];
    int capacidad;

    /* Si el parque no existe, crear directamente sin submenú */
    if(*parque == NULL){
        leerTexto("\nNombre del parque: ", nombreParque);
        capacidad   = leerEntero("Capacidad maxima: ");
        horaInicio  = leerHora("Hora de inicio (ej: 0900): ");
        horaTermino = leerHora("Hora de termino (ej: 2000): ");
        if(!validarTexto(nombreParque) || !validarCapacidad(capacidad) || !validarHorario(horaInicio, horaTermino)){
            printf("Datos invalidos. Intente nuevamente.\n");
            return;
        }
        *parque = crearParque(nombreParque, capacidad, horaInicio, horaTermino);
        if(*parque == NULL){
            printf("Error al crear el parque.\n");
            return;
        }
        printf("Parque \"%s\" creado exitosamente.\n", (*parque)->nombre);
        return;
    }

    /* Si el parque ya existe, mostrar menu de gestion */
    do{
        printf("\n==============================\n");
        printf("      GESTION DEL PARQUE      \n");
        printf("==============================\n");
        printf("1) Ver informacion del parque.\n");
        printf("2) Modificar nombre del parque.\n");
        printf("3) Modificar capacidad maxima.\n");
        printf("4) Modificar horario del parque.\n");
        printf("5) Ver zonas del parque.\n");
        printf("6) Ver todas las atracciones.\n");
        printf("0) Volver.\n");
        printf("==============================\n");
        opcion = leerEntero("Ingrese una opcion: ");

        switch(opcion){
            case 1:
                printf("\n");
                mostrarDatosParque(*parque);
                break;
            case 2:
                leerTexto("\nNuevo nombre del parque: ", nuevoNombre);
                if(!validarTexto(nuevoNombre)){
                    printf("Nombre invalido.\n");
                    break;
                }
                free((*parque)->nombre);
                (*parque)->nombre = (char*)malloc((strlen(nuevoNombre)+1) * sizeof(char));
                strcpy((*parque)->nombre, nuevoNombre);
                printf("Nombre actualizado correctamente.\n");
                break;
            case 3:
                nuevaCapacidad = leerEntero("\nNueva capacidad maxima: ");
                if(!validarCapacidad(nuevaCapacidad)){
                    printf("Capacidad invalida. Debe ser mayor a 0.\n");
                    break;
                }
                if(nuevaCapacidad < (*parque)->datos->visitantesActuales){
                    printf("No se puede reducir por debajo de los visitantes actuales (%d).\n", (*parque)->datos->visitantesActuales);
                    break;
                }
                (*parque)->datos->capacidadMax = nuevaCapacidad;
                printf("Capacidad maxima actualizada a %d.\n", nuevaCapacidad);
                break;
            case 4:
                horaInicio  = leerHora("Nueva hora de inicio (ej: 0900): ");
                horaTermino = leerHora("Nueva hora de termino (ej: 2000): ");
                if(!validarHorario(horaInicio, horaTermino)){
                    printf("Horario invalido.\n");
                    break;
                }
                (*parque)->datos->horaInicio  = horaInicio;
                (*parque)->datos->horaTermino = horaTermino;
                printf("Horario actualizado correctamente.\n");
                break;
            case 5:
                printf("\n");
                mostrarZonasEnOrden((*parque)->raizZonas);
                break;
            case 6:
                mostrarZonasConAtracciones((*parque)->raizZonas);
                break;
            case 0:
                printf("Volviendo al menu principal...\n");
                break;
            default:
                printf("\n** Opcion invalida. **\n");
        }
    }while(opcion != 0);
}

/************************
 * FUNCION: menuParque
 * DESCRIPCION: presenta el menu principal del software de gestion del parque
 * RETORNO: nada
 ************************/
void menuPrincipal(struct Parque **parque, int *opcionSeleccionada){

    printf("\n==============================\n");
    printf("        MENU PRINCIPAL          \n");
    printf("==============================\n");
    if(*parque == NULL){
        printf("Bienvenido al sistema de gestion de IBCLandia.\n");
        printf("Para comenzar, configure el parque.\n");
        printf("1) Crear parque.\n");
        printf("9) Salir.\n");
    }else{
        printf("1) Gestionar parque.\n");
        printf("2) Gestionar zonas.\n");
        printf("3) Gestionar atracciones.\n");
        printf("4) Gestionar visitantes.\n");
        printf("5) Gestionar entradas.\n");
        printf("6) Gestionar filas de espera.\n");
        printf("7) Reportes del parque.\n");
        printf("8) Cargar datos de prueba.\n");
        printf("9) Salir.\n");
    }
    printf("==============================\n");
    *opcionSeleccionada = leerEntero("Ingrese una opcion: ");
    
    if(*opcionSeleccionada != 1 && *opcionSeleccionada != 9 && *parque == NULL){
        printf("\nDebe crear el parque primero (opcion 1).\n");
        return;
    }

    switch(*opcionSeleccionada){
        case 1:
            menuParque(parque);
            break;
        case 2: 
            menuZonas(*parque);             
            break;
        case 3: 
            menuAtracciones(*parque);       
            break;
        case 4: 
            menuVisitantes(*parque);        
            break;
        case 5: 
            menuEntradas(*parque);          
            break;
        case 6: 
            menuFilas(*parque);             
            break;
        case 7: 
            menuReportes(*parque);          
            break;
        case 8: 
            cargarDatosPrueba(*parque);     
            break;
        case 9: 
            printf("Saliendo de la aplicacion...\n");        
            break;
        default: 
            printf("\n** Opcion invalida. **\n");
    }
}


/************************
 * FUNCION: main
 * DESCRIPCION: inicia el programa y ejecuta el menu general
 * RETORNO: retorna 0 al finalizar
 ************************/
int main(){
    int opcion = 0;
    struct Parque *parque = NULL;
    while(opcion != 9){
        menuPrincipal(&parque, &opcion);
    }
    liberarParque(parque);
    return 0;
}