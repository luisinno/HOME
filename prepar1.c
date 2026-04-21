// PARCIAL 2024: consumo vivienda
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#define NUM_MESES 12
#define NUM_VIVIENDAS 25

// DEFINICIONES GLOBALES DE TIPOS 
typedef struct tipoVivienda {
    char idCatastro[21];
    char propietario[80];
    char direccion [128];
    float superficie;
    float consumos [NUM_MESES];  
} tipoVivienda;

//PROTOTIPOS DE FUNCIONES
void cargarRegistrosAleatorios(tipoVivienda *v, int num); // num y numV se piden por teclado para ver con que numero de viviendas se trabaja, y asi no tener que usar el numero fijo del define, aunque el define se puede usar para limitar el numero maximo de viviendas a cargar, y asi no tener problemas de memoria 

int procesarConsumos (tipoVivienda *viviendas, int numV, float *conMedioViviendas, float *conMaxViviendas, float *conMedioMeses, float *conMaxMeses );

void mostrarRegistros(tipoVivienda *v, int num);

void mostrarConsumos(tipoVivienda *v, float *conMedioViviendas, float *conMaxViviendas, float *conMedioMeses, float *conMaxMeses, int numV); // todos los datos son de entrada, muestra en pantalla el array de consumos y los arrays resultado de maximos y medias
int main(void) {

    tipoVivienda viviendas [NUM_VIVIENDAS]; //array viviendas
    int numV;  //numero de viviendas
    int resultado; //retorno de la funcion procesarConsumos
    int i, j; //contadores para bucles

    //Arrays de resultados de la funcion procesarConsumos
    float conMedioViviendas [NUM_VIVIENDAS]; // promedio consumo agua por vivienda
    float conMaxViviendas [NUM_VIVIENDAS]; // consumo maximo por vivienda
    float conMedioMeses [NUM_MESES]; // promedio consumo agua por mes (para todas las viviendas)
    float conMaxMeses [NUM_MESES]; // consumo maximo por mes (para todas las viviendas)

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
    srand(time(NULL));// INICIAR SEMILLA GENERADOR DE NUMEROS ALEATORIOS, si no se inicia, no da error de ejecucion, pero cada vez que se ejecute el programa se generaran LOS MISMOS numeros aleatorios, con el tiempo como semilla, cada vez que se ejecute el programa se generaran numeros aleatorios diferentes; se inicia con el valor de reloj del ordenador
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------



//Leer tamaño de viviendas a cargar por teclado, con un mensaje que indique el numero maximo de viviendas a cargar (NUM_VIVIENDAS)
    printf("Introduce el numero de viviendas a cargar (max %d): ", NUM_VIVIENDAS);
    scanf("%d", &numV);
    while (numV < 1 || numV > NUM_VIVIENDAS) {
        printf("Numero de viviendas no valido. Introduce un numero entre 1 y %d: ", NUM_VIVIENDAS);
        scanf("%d", &numV);
    }
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------







//PROCESO
//Generamos datos para el array de viviendas de forma aleatoria (pero coherente, con una funcion que se encargue de generar los datos de cada vivienda, y luego mostramos los datos generados para comprobar que son correctos, y luego llamamos a la funcion procesarConsumos para obtener los resultados, y finalmente mostramos los resultados obtenidos

    cargarRegistrosAleatorios(viviendas, numV);

//Mostrasmos el array de viviendas para comprobar que se han generado los datos de forma correcta, (con una funcion que recorra el array de viviendas y muestre los datos de cada vivienda, incluyendo el idCatastro, propietario, direccion, superficie y consumos por mes
    mostrarRegistros(viviendas, numV);

//Generamos los promedios y los máximos de consumo por vivienda y por mes, (llamando a la función procesarConsumos, que se encargará de recorrer el array de viviendas y calcular los promedios y máximos, y guardarlos en los arrays correspondientes, y devolver un código de error en caso de que haya algún problema con los datos de entrada (punteros NULL, tamaño del vector no válido, etc)
    resultado = procesarConsumos (viviendas, numV, conMedioViviendas, conMaxViviendas, conMedioMeses, conMaxMeses); //viviendas y numV son de entrada ya que los hemos cargado en cargarRegistrosAleatorios, y los arrays de resultados son de salida, ya que la función se encargará de calcular los promedios y máximos y guardarlos en esos arrays, para luego mostrarlos al usuario

//Control de errores de la función procesarConsumos, (si el resultado es negativo, mostramos un mensaje de error indicando el código de error devuelto por la función, y terminamos la ejecución del programa con el mismo código de error, para que el usuario pueda saber qué ha fallado y corregirlo; si el resultado es positivo o cero, mostramos los resultados obtenidos (promedios y máximos) utilizando una función que se encargue de mostrar los resultados de forma clara y ordenada
    if (resultado != 0) { //ya que return 0 es el return de main
        printf("Error en el procesamiento de consumos: %d\n", resultado);
        return resultado;
    }

//Mostramos los promedios y máximos de consumo por vivienda y por mes, utilizando una función que se encargue de mostrar los resultados de forma clara y ordenada, indicando el número de vivienda o el número de mes correspondiente a cada resultado, para que el usuario pueda interpretar fácilmente los resultados obtenidos
    mostrarConsumos(viviendas, conMedioViviendas, conMaxViviendas, conMedioMeses, conMaxMeses, numV); //todos los datos son de entrada, muestra en pantalla el array de consumos y los arrays resultado de maximos y medias

    return 0;
}   


//FIN DE LA FUNCION MAIN
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
//_____________________________________________________________________________________________________________________________________________________________
int procesarConsumos (tipoVivienda *viviendas, int numV, float *conMedioViviendas, float *conMaxViviendas, float *conMedioMeses, float *conMaxMeses ){
int i,j;
{
    int i, j;
    //precondicionadas
    if (viviendas == NULL)
        return -1;
    if (numV <= 0 || numV > NUM_VIVIENDAS)
        return -2;
    if (conMedioViviendas == NULL || conMaxViviendas == NULL || conMedioMeses == NULL || conMaxMeses == NULL ) //si usamos &&, usamos != de NULL en vez de ==, ya que con que uno sea igual entramos al return
        return -3;

}


//PRIMERA TAREA, RECORRIDO HACIA ABAJO PARA LAS VIVIENDAS Y A LA IZQ PARA LOS CONSUMOS DE LAS VIVIENDAS

for (i = 0; i < numV; i++) {

    conMedioViviendas [i] = 0;
    conMaxViviendas [i] = viviendas [i].consumos[0]; // se puede iniciar a 0.0 o a numnegativo porque todos los datos de este array van a ser mayores de 0

    for (j = 0; j < NUM_MESES; j++) {
        conMedioViviendas[i] += viviendas[i].consumos[j];
        if (viviendas[i].consumos[j] > conMaxViviendas[i])
        conMaxViviendas[i] = viviendas[i].consumos[j];
    }
    conMedioViviendas[i]/= NUM_MESES;
}


// TAREA 2

for (i = 0; i < NUM_MESES; i++) {

    conMedioMeses [i] = 0;
    conMaxMeses [i] = viviendas [0].consumos[i]; // se puede iniciar a 0.0 o a numnegativo porque todos los datos de este array van a ser mayores de 0

    for (j = 0; j < numV; j++) {
        conMedioMeses[i] += viviendas[j].consumos[i];
        if (viviendas[j].consumos[i] > conMaxMeses[i])
        conMaxMeses[i] = viviendas[j].consumos[i];
    }
    conMedioMeses[i]/=numV;
}



//  XTRA EASY Apartado 3.0 (no el del archivo, uno más facil)
// hacer una llamada a la funcion que hemos decodificado
// prototipo de fundion a iniciar: int procesarConsumos {tipoVivienda *viviendas, int numv, float *conMedioViviendas, float *conMaxViviendas, float *conMedioMeses, float *conMaxMeses };

//foto
struct tipoVivienda viviendas[NUM_VIVIENDAS];
float conMedioViviendas [NUM_VIVIENDAS], conMaxViviendas [NUM_VIVIENDAS], conMedioMeses [NUM_MESES], conMaxMeses [NUM_MESES];
int resultado, numV;
resultado = procesarConsumos (viviendas, numV, conMedioViviendas, conMaxViviendas, conMedioMeses, conMaxMeses);

return 0;
}
// FIN EXAMEN 2024
// apartado 3 real
// PROGRAMA COMPLETO PARA QUE FUNCIONE

// void cargarRegistrosAleatorios(struct tipoVivienda *v, int num);



// void mostrarRegistros(struct tipoVivienda *v, int num);
// aleatorios pero lo mas proximos a la realidad para que sean coherentes










void cargarRegistrosAleatorios(struct tipoVivienda *v, int num) {

const int VPP = 4;//viviendas por persona, para que no haya mas de 4 viviendas por propietario, y asi no se repitan tanto los nombres VIVIENDAS POR PISO
    int i, j;
    int a, b;

    static char comunidad [] = "Calle del Pino, n45";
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



// bucle que recorra todas las viviendas

// ESQUEMA del tratamiento para la generacion y carga de los datos de cada vivienda, dentro del bucle de viviendas
for (i = 0; i < num; i++) {

    v[i].idCatastro;
    v[i].propietario;
    v[i].direccion;
    v[i].superficie;

    for (j = 0; j < NUM_MESES; j++)
        v[i].consumos[j]



}


// bucle idCatastro

for (i = 0; i < num; i++) {
// generacion PREFERENCIA CATASTRAL: 20 caracteres. ej: 9876543 AB 1234 C 0001 XY
    for (j = 0; j < 7; j++)   // 7 caracteres numericos '0' a '9'
        sprintf(&v[i].idCatastro[j], "%c", (char)('0' + random() % 10)); //generamos un numero aleatorio entre 0-9 y lo convertimos a char sumandole el codigo ASCII de '0', y lo guardamos en el idCatastro, en la posicion j
    for (j = 7; j < 9; j++)   // 2 caracteres alfabeticos 'A' a 'Z'
        sprintf(&v[i].idCatastro[j], "%c", (char)('A' + random() % 26));
    for (j = 9; j < 13; j++)   // 4 caracteres numericos '0' a '9'
        sprintf(&v[i].idCatastro[j], "%c", (char)('0' + random() % 10));
    sprintf(&v[i].idCatastro[13], "%c", (char)('A' + random() % 26)); // 1 caracter alfabetico 'A' a 'Z'
    for (j = 14; j < 18; j++)   // 4 caracteres numericos '0' a '9'
        printf(&v[i].idCatastro[j], "%c", (char)('0' + random() % 10));
    for (j = 18; j < 20; j++)   // 2 caracteres alfabeticos 'A' a 'Z'
        printf(&v[i].idCatastro[j], "%c", (char)('A' + random() % 26));
    sprintf(&v[i].idCatastro[20], "%c", '\0'); // caracter de fin de cadena

}
// propietario: nombres y apellidos a partir de los arrays nimbres y apellidos

sprintf(v[i].propietario, "%s %s %s", 
                        nombres [random() % numNombres ], 
                        apellidos [random() % numApellidos],
                        apellidos [random() % numApellidos]); //generamos un apellido y un nombre aleatorio y lo guardamos en propietario


// direccion piso y letra de vivienda
// 1-A 1-B 1-C 1-D 2-A 2-B 2-C 2-D 3-A 3-B 3-C 3-D 4-A 4-B 4-C 4-D
sprintf(v[i].direccion, "%d-%c", comunidad, i/VPP+1, (char)('A' + i%VPP)); //generamos la direccion a partir de la comunidad, el numero de piso y la letra de la vivienda, usando VPP para limitar el numero de viviendas por piso



// GENERACION superficie en m2 (min 45.00 , max 120.99) 

a = (45 + random() % 76); //  entero de 45 a 120                 (generamos un numero aleatorio entre 45-120)
b = random() % 100; // entero de 0 a 99 para los decimales
v[i].superficie = a + b/100.0f; // float de 45.00 a 120.99       (sumamos el numero entero con el decimal para obtener la superficie con dos decimales)

//GENERACION CONSUMO AGUA en m3 entre 2.0 y 25.0
    //(random() %231 + 20) / 100.0f + 2.0f; // entero entre 20 y 230+20=250
    // /10.0f para obtener un numero float entre 2.0 y 25.0 con un decimal
for (j = 0; j < NUM_MESES; j++)
    v[i].consumos[j] = (random() % 231 + 20) / 10.0f; // entero entre 20 y 230+20=250, dividido por 10 para obtener un numero float entre 2.0 y 25.0 con un decimal



}










void mostrarRegistros(tipoVivienda *viviendas, int numV) {

    int i, j;
    for (i = 0; i < numV; i++){
        printf("----------------------------------------\n");
        printf("Vivienda    %d\n",  i+1);
        printf("Ref.Catastral %.7s %.2s %.4s %.1s %.4s %.2s\n",
            viviendas[i].idCatastro,        viviendas[i].idCatastro +7,     viviendas[i].idCatastro +9,   viviendas[i].idCatastro +13,    viviendas[i].idCatastro +14,  viviendas[i].idCatastro +18, );
        printf("Propietario: %s\n", viviendas[i].propietario);
        printf("Direccion: %s\n", viviendas[i].direccion);
        printf("Superficie: %.2f m2\n", viviendas[i].superficie);  
        printf("Consumos m3:\n");
        for (j = 0; j < NUM_MESES; j++) 
            printf("%6.1f", viviendas[i].consumos[j]);
        printf("\n");
    }
}




void mostrarConsumos(tipoVivienda *viviendas, float *conMedioViviendas, float *conMaxViviendas, float *conMedioMeses, float *conMaxMeses, int numV) {

    int i, j;
    char mes_x[10];

    //Cabeceras
    printf("Vivienda   ");
    for (j = 0; j < NUM_MESES; j++) {
    sprintf(mes_x, "Mes %s%d", j);
    printf("%6s", mes_x);
}

printf(" | Med | Max |\n");

printf("-------------------------------------------------------------\n");
for (j = 1; j <= NUM_MESES; j++) {
    printf("----");
printf(" | ---- | ---- |\n");
}

for (i = 0; i < numV; i++) {
    printf("Vivienda %s", viviendas[i].direccion);
    for (j = 0; j < NUM_MESES; j++) 
        printf("%6.1f", viviendas[i].consumos[j]);

    printf(" | %6.1f | %6.1f |\n", conMedioViviendas[i], conMaxViviendas[i]);
}

printf("Med");
for (j = 0; j < NUM_MESES; j++) 
    printf("%6.1f", conMedioMeses[j]);
printf(" |      |\n");

printf("Max");
for (j = 0; j < NUM_MESES; j++) 
    printf("%6.1f", conMaxMeses[j]);
printf(" |      |\n");
}