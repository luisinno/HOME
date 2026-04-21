// EJ NUMEMPLEADOS 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>


typedef struct empleados {
    char apellidos[30];
    char nombre[15];
    int  matricula;
    //char bufferRelleno[50000];
} tipoEmpleado;


void cargarRegistrosAleatorios(tipoEmpleado * empleados, int numEmpleados); // Paso 3: array de estructura 
void cargarUnRegistro(tipoEmpleado * empleado);

void mostrarRegistro(tipoEmpleado empleado); //  
void mostrarRegistrosRef(tipoEmpleado ** refsEmpleados, int numEmpleados); // Paso 5: b . matriz de punteros
void mostrarRegistros(tipoEmpleado * empleados, int numEmpleados); // Paso 5: a . matriz de registros

void ordenarRegistrosRefApellido(tipoEmpleado ** refsEmpleados, int numEmpleados); // Paso 7
void ordenarRegistrosApellido(tipoEmpleado * empleados, int numEmpleados); // Paso 6


#define NUM_EMPLEADOS   10


int
main(void)
{
    tipoEmpleado regEmpleados[NUM_EMPLEADOS], unEmpleado; // Paso 1: matriz de registros de tipoEmpleado (10 o 20 registros) (NUM_EMPLEADOS 10 registros)
    tipoEmpleado *regEmpleadosRef[NUM_EMPLEADOS]; // Paso 2: matriz de 10 registros de tipo puntero a estructura
    int i;
    clock_t tiempoInicial, tiempoFinal;
    
    
    
    cargarRegistrosAleatorios(regEmpleados, NUM_EMPLEADOS);
    
    //mostrarRegistros(regEmpleados, NUM_EMPLEADOS);
    
    printf("\n\n Jugando con un único registro: \n");
    unEmpleado = regEmpleados[2];
    mostrarRegistro(unEmpleado);
    mostrarRegistro(regEmpleados[2]);
    mostrarRegistros(&unEmpleado, 1);
    
    //    cargarUnRegistro(&unEmpleado);
    //    printf("\n\nEl registrocargado es: \n");
    //    mostrarRegistro(unEmpleado);
    //    printf("\ny el registro regEmpleados[2] es: \n");
    //    mostrarRegistro(regEmpleados[2]);
    
    for (i = 0; i < NUM_EMPLEADOS; i++) //Paso 4
	    regEmpleadosRef[i] = &regEmpleados[i]; // bucle
    
    printf("\n\nValores no clasificados (a través matriz punteros): \n");
    mostrarRegistrosRef(regEmpleadosRef, NUM_EMPLEADOS);
    
    tiempoInicial = tiempoFinal = clock (); // clock devuelve el numero de paso del reloj del procesador que ha transcurrido desde que el programa empezó
    ordenarRegistrosRefApellido(regEmpleadosRef, NUM_EMPLEADOS);
    tiempoFinal = clock (); //hemos guardado el tiempo inicial y ahora guardamos el tiempo final, al restar 
    
    
    printf("\n\nValores clasificados (a través matriz punteros): \n");
    printf("Tiempo tardado: %f\n",(tiempoFinal-tiempoInicial)/(double)CLOCKS_PER_SEC); //divido para tener los segundos
    mostrarRegistrosRef(regEmpleadosRef, NUM_EMPLEADOS);
    
    printf("\n\nAhora valores no clasificados matriz de registros original: \n");
    mostrarRegistros(regEmpleados, NUM_EMPLEADOS);
    
    tiempoInicial = tiempoFinal = clock ();
    ordenarRegistrosApellido(regEmpleados, NUM_EMPLEADOS);
    tiempoFinal = clock ();
    
    printf("\n\nAhora valores clasificados matriz de registros original: \n");
    printf("Tiempo tardado: %f\n",(tiempoFinal-tiempoInicial)/(double)CLOCKS_PER_SEC);
    mostrarRegistros(regEmpleados, NUM_EMPLEADOS);
    
    return 0;
}

void
cargarRegistrosAleatorios(tipoEmpleado * empleados, int numEmpleados) // Paso 3: llamada array a matriz de registros
{
    int i;
    static char apellidos [][15] = {"ALONSO","ALVAREZ","ARBESU", //cadena : la longitud de cada cadena max es 15, al no declarar el primer corchete, no limitamos el numero de manera que podemos añadir/quitar sin problemas
        "DOMINGUEZ","FERNANDEZ","FLORIANO",
        "GONZALEZ","GOMEZ","GUTIERREZ",
        "MARTIN", "MORO", "PEREZ","TURRION",
        "ZAMBRANO"};
    static char nombres [][15] = {"ALVARO","ARSENIO","DOMINGO", //   "    "    "   "  "   " 15
        "FELIPE","FATIMA","FABIAN",
        "GONZALO","PEDRO","PATRICIA",
        "TOMAS", "ZOILO"};
    int numApellidos = sizeof(apellidos)/15; //calculamos cuantos apellidos/nombres hay, ya que no lo sabemos por no haberlo declarado
    int numNombres = sizeof(nombres)/15;
    char buffer[5];
    
    srandom(time(NULL));
    for (i = 0; i < numEmpleados; i++) {
        sprintf(empleados[i].apellidos,"%s %s",apellidos[random() % numApellidos], //formatea y guardame en apellidos un valor entre 0-numApellidos-1 (0-15), saca un valor aleatorio de la matriz, eligiendo un apellido al azar
                apellidos[random() % numApellidos]);
        sprintf(empleados[i].nombre,"%s",nombres[random() % numNombres]);
        sprintf(buffer,"%c%c%c%c",(char)('0' + random() % 10), //numero aleatorio de 4 digitos, cada caracter es un codigo ASCII (0-9)y se lo sumo al codigo ASCII 0, obteniendo un num (0-9)
                (char)('0' + random() % 10),
                (char)('0' + random() % 10),
                (char)('0' + random() % 10));
        empleados[i].matricula = atoi(buffer); // atoi hace que una cadena si contiene dígitos se convierta a un entero
    }
}


void
cargarUnRegistro(tipoEmpleado * empleado) //Paso 8 a
{
    /*
    /* Esta función recibe un ÚNICO REGISTRO de tipo tipoEmpleado
    /* y el alumno debe escribir el código necesario para que
    /* se pidan los datos necesarios por pantalla y cargar
    /* los campos del registro con los datos introducidos 
    /* por teclado por el usuario*/
    
    
    printf("apellido: ");
    fflush (stdin);
    gets(empleado->apellidos);
    printf("nombre: ");
    fflush (stdin);
    gets(empleado->nombre);
    printf("matricula: ");
    scanf("%d", &empleado->matricula);
}


void
mostrarRegistro(tipoEmpleado empleado) // Paso 8 b
{
    /*
    /* Esta función muestra por pantalla y en una única línea 
    /* los datos almacenados en los campos del registro
    /* recibido
        */
    printf ("%s, %s, %d\n", empleado.nombre, empleado.apellidos,
    empleado.matricula); //en vez de hacerlo asi, pasar mejor por referencia las estructuras, con ->. usar (const tipoEmpleado *empleado)
}


void
mostrarRegistros(tipoEmpleado * empleados, int numEmpleados) // Paso 5: a
{
    /*
     * Esta función recibe un vector de registros de tipoEmpleado
     * de tamaño numEmpleados, y muestra por pantalla el contenido
     * de los campos de todos los registros de dicho vector, un 
     * registro por línea
     */
    int i;
    for (i=0; i < numEmpleados; i++){
        printf ("%s, %s, %d\n", empleados[i].nombre, empleados[i].apellidos,
        empleados[i].matricula);
    }
}





void
mostrarRegistrosRef(tipoEmpleado ** refsEmpleados, int numEmpleados) // Paso 5: b
{
    /*
    /* Esta función recibe un vector de  punteros a registros de
    /* tipoEmpleado, de tamaño numEmpleados (el vector), y muestra por pantalla
    /* el contenido de los campos de todos los registros referenciados
    /* por los punteros del vector, mostrando un registro por línea
     */


int i;
    for (i=0; i < numEmpleados; i++){
        printf ("%s, %s, %d\n", refsEmpleados[i]->nombre, refsEmpleados[i]->apellidos,
        refsEmpleados[i]->matricula);
    }
}





void
ordenarRegistrosApellido(tipoEmpleado * empleados, int numEmpleados) // Paso 6 : por el método de la burbuja: compara e intercambia
{
    int i,j; // i lo llama pasadas
    tipoEmpleado temp;
    
    for (i = 0; i < numEmpleados - 1 ; i++) {
        for (j = numEmpleados-1; j > i; j--) {
            if ((strcmp(empleados[j].apellidos, empleados[j - 1].apellidos)) < 0) { // strcmp compara cadenas
                temp = empleados[j];
                empleados[j] = empleados[j - 1];
                empleados[j - 1] = temp;
            }
        }
    }
}

void
ordenarRegistrosRefApellido(tipoEmpleado ** refsEmpleados, int numEmpleados) //Paso 7
{
        /*
         * Esta función es análoga a la función ordenarRegistrosApellido
         * pero con la diferencia que en vez de recibir un vector de 
         * registros, recibe un vector de punteros a registros. La función
         * utiliza el mismo algoritmo de ordenación (burbuja) para ordenar
         * pero en vez de ordenar los registros, se ordenará el vector
         * de punteros, utilzando la información del campo apellidos
         * del registro apuntado. 
         */

    int i,j; // i lo llama pasadas
    tipoEmpleado *temp; //como ahora estamos ordenando punteros, usamos *temp

        for (i = 0; i < numEmpleados - 1 ; i++) {
        for (j = numEmpleados-1; j > i; j--) {
            if ((strcmp(refsEmpleados[j] -> apellidos, refsEmpleados[j - 1] -> apellidos)) < 0) { // strcmp compara cadenas, como ahora estamos ordenando punteros, usamos ->
                temp = refsEmpleados[j];
                refsEmpleados[j] = refsEmpleados[j - 1];
                refsEmpleados[j - 1] = temp;
            }
        }
    }







}