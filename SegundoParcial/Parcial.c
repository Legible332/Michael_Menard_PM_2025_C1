#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define NUM_SENSORES 3
#define LECTURAS 5
#define TEMP_MIN -50.0
#define TEMP_MAX 150.0

/* Limpia buffer */
void limpiarBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Struct de sensores */
typedef struct 
{
    int id;
    char nombre[20];
    float lecturas[LECTURAS];
    float promedio;
} Sensor;

/* Prototipos */
void inicializar(Sensor s[], int n);
void capturarLecturas(Sensor s[], int n);
void calcularPromedios(Sensor s[], int n);
int indiceMaxPromedio(const Sensor s[], int n);  // De vuelta a const
int buscarPorId(Sensor s[], int n, int id);
void mostrarSensor(const Sensor* x, float umbral);
void reporte(const Sensor s[], int n, float umbral);
int debeActivarVentilador(float promedio, float umbral);
int menu();
float leerTemperaturaValidada(int i, int j);
int leerEnteroRango(const char *msg, int min, int max);
float leerUmbral();

int main()
{
    Sensor sens[NUM_SENSORES];  // Nombre abreviado
    int opcion;
    int lecturasCapturadas = 0;
    int promediosCalculados = 0;
    float umbral = 45.0;

    inicializar(sens, NUM_SENSORES);

    do
    {
        opcion = menu();

        switch (opcion)
        {
            case 1:
                capturarLecturas(sens, NUM_SENSORES);
                lecturasCapturadas = 1;
                promediosCalculados = 0;
                break;

            case 2:
                if (!lecturasCapturadas)
                {
                    printf("\nDebe capturar lecturas primero.\n");
                }
                else
                {
                    calcularPromedios(sens, NUM_SENSORES);
                    promediosCalculados = 1;
                    printf("\nPromedios calculados correctamente.\n");
                }
                break;

            case 3:
                if (!promediosCalculados)
                {
                    printf("\nDebe capturar lecturas y calcular promedios primero.\n");
                }
                else
                {
                    umbral = leerUmbral();
                    reporte(sens, NUM_SENSORES, umbral);
                }
                break;

            case 4:
            {
                int id = leerEnteroRango("Ingrese el ID del sensor (1-3): ", 1, 3);
                int pos = buscarPorId(sens, NUM_SENSORES, id);

                if (pos == -1)
                {
                    printf("\nSensor no encontrado.\n");
                }
                else
                {
                    mostrarSensor(&sens[pos], umbral);
                }
                break;
            }

            case 5:
                printf("\nSaliendo...\n");
                break;

            default:
                printf("\nOpción no válida.\n");
        }

    }
    while (opcion != 5);

    return 0;
}

/* Inicializar sensores */
void inicializar(Sensor s[], int n)
{
    int i = 0;
    while (i < n)
    {
        s[i].id = i + 1;
        sprintf(s[i].nombre, "Sensor_%d", i + 1);
        s[i].promedio = 0;

        int j = 0;
        while (j < LECTURAS)
        {
            s[i].lecturas[j] = 0;
            j++;
        }
        i++;
    }
}

/* Captura de lecturas */
void capturarLecturas(Sensor s[], int n)
{
    printf("\n=== CAPTURA DE LECTURAS ===\n");

    int i = 0;
    while (i < n)
    {
        printf("\n%s:\n", s[i].nombre);

        int j = 0;
        while (j < LECTURAS)
        {
            s[i].lecturas[j] = leerTemperaturaValidada(i, j);
            j++;
        }
        i++;
    }

    printf("\nLecturas capturadas.\n");
}

/* Lectura validada */
float leerTemperaturaValidada(int i, int j)
{
    float temp;
    int valido = 0;

    do
    {
        printf("Lectura %d del sensor %d: ", j + 1, i + 1);
        if (scanf("%f", &temp) == 1)  // Check directo
        {
            limpiarBuffer();
            if (temp >= TEMP_MIN && temp <= TEMP_MAX)
            {
                valido = 1;
            }
            else
            {
                printf("Valor fuera de rango. Intente de nuevo.\n");
            }
        }
        else
        {
            limpiarBuffer();
            printf("Entrada inválida. Intente de nuevo.\n");
        }
    }
    while (!valido);

    return temp;
}

/* Calcular promedios */
void calcularPromedios(Sensor s[], int n)
{
    int i = 0;
    while (i < n)
    {
        float suma = 0;

        int j = 0;
        while (j < LECTURAS)
        {
            suma += s[i].lecturas[j];
            j++;
        }

        s[i].promedio = suma / LECTURAS;
        i++;
    }
}

/* Índice del mayor promedio */
int indiceMaxPromedio(const Sensor s[], int n)  // Const de vuelta
{
    int idx = 0;

    int i = 1;
    while (i < n)
    {
        if (s[i].promedio > s[idx].promedio)
        {
            idx = i;
        }
        i++;
    }

    return idx;
}

/* Buscar por ID */
int buscarPorId(Sensor s[], int n, int id)
{
    int i = 0;
    while (i < n)
    {
        if (s[i].id == id)
        {
            return i;
        }
        i++;
    }
    return -1;
}

/* Mostrar un sensor */
void mostrarSensor(const Sensor* x, float umbral)
{
    printf("\nSensor encontrado:\n");
    printf("ID: %d\n", x->id);
    printf("Nombre: %s\n", x->nombre);
    printf("Lecturas: ");

    int j = 0;
    while (j < LECTURAS)
    {
        printf("%.2f ", x->lecturas[j]);
        j++;
    }

    printf("\nPromedio: %.2f °C\n", x->promedio);
    printf("Ventilador: %s\n", debeActivarVentilador(x->promedio, umbral) ? "ON" : "OFF");
}

/* Reporte general */
void reporte(const Sensor s[], int n, float umbral)
{
    int idxMax = indiceMaxPromedio(s, n);  // Sin cast

    printf("\n===== REPORTE GENERAL =====\n");
    printf("ID  Nombre     Promedio  Ventilador\n");
    printf("--------------------------------------\n");

    int i = 0;
    while (i < n)
    {
        printf("%d %s %.2f %s\n",  // Sin alineación perfecta
               s[i].id,
               s[i].nombre,
               s[i].promedio,
               debeActivarVentilador(s[i].promedio, umbral) ? "ON" : "OFF");
        i++;
    }

    printf("--------------------------------------\n");
    printf("Mayor promedio: %s (%.2f °C)\n",
           s[idxMax].nombre,
           s[idxMax].promedio);
}

/* Ver si activa el ventilador */
int debeActivarVentilador(float promedio, float umbral)
{
    return promedio > umbral;
}

/* Menú */
int menu()
{
    int opcion;

    printf("\n===== MENÚ =====\n");
    printf("1. Capturar lecturas\n");
    printf("2. Calcular promedios\n");
    printf("3. Mostrar reporte\n");
    printf("4. Buscar sensor por ID\n");
    printf("5. Salir\n");
    printf("=================\n");

    opcion = leerEnteroRango("Seleccione una opción: ", 1, 5);

    return opcion;
}

/* Leer entero validado */
int leerEnteroRango(const char *msg, int min, int max)
{
    int valor, valido = 0;

    do
    {
        printf("%s", msg);
        if (scanf("%d", &valor) == 1)
        {
            limpiarBuffer();
            if (valor >= min && valor <= max)
            {
                valido = 1;
            }
            else
            {
                printf("Valor inválido. Intente de nuevo.\n");
            }
        }
        else
        {
            limpiarBuffer();
            printf("Entrada inválida. Intente de nuevo.\n");
        }
    }
    while (!valido);

    return valor;
}

/* Leer el umbral */
float leerUmbral()
{
    float u;
    int valido = 0;

    printf("\nIngrese el umbral del ventilador: ");

    do
    {
        if (scanf("%f", &u) == 1)
        {
            limpiarBuffer();
            if (u >= TEMP_MIN && u <= TEMP_MAX)
            {
                valido = 1;
            }
            else
            {
                printf("Valor inválido. Intente de nuevo: ");
            }
        }
        else
        {
            limpiarBuffer();
            printf("Entrada inválida. Intente de nuevo: ");
        }
    }
    while (!valido);

    return u;
}

