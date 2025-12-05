/******************************************************************************/
/*           Programación para mecatrónicos                                   */
/*  Nombre:    MIchael Sebastian Menard Vargas                                */
/*  Matricula: 2025-0523                                                      */
/*  Seccion:   Sabados                                                        */
/*  Practica:  SEEN.c                                                         */
/*  Fecha:     22/11/2025                                                     */                       
/* Link Practica: https://github.com/Legible332/Michael_Menard_PM_2025_C1     */
/******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMIGRANTES 1000
#define FILE_NAME "emigrantes.dat"

typedef struct
{
    char nombre[40];
    int edad;
    char genero;            // 'M', 'F', 'O'
    char destino[40];       // País de destino
    char motivo[60];        // Motivo de emigración
    int anioSalida;         // Año en que emigró
    char nivelEducativo[30];
} Emigrante;

Emigrante lista[MAX_EMIGRANTES];
int totalEmigrantes = 0;

/* ----------------- UTILIDADES ----------------- */

void limpiarBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void pausar()
{
    printf("\nPresione ENTER para continuar...");
    limpiarBuffer();
}

/* ----------------- ARCHIVOS ----------------- */

void cargarDesdeArchivo()
{
    FILE *f = fopen(FILE_NAME, "rb");
    if (f == NULL)
        return;

    fread(&totalEmigrantes, sizeof(int), 1, f);

    if (totalEmigrantes > 0 && totalEmigrantes <= MAX_EMIGRANTES)
        fread(lista, sizeof(Emigrante), totalEmigrantes, f);
    else
        totalEmigrantes = 0;

    fclose(f);
}

void guardarEnArchivo()
{
    FILE *f = fopen(FILE_NAME, "wb");
    if (f == NULL)
    {
        printf("Error al guardar el archivo.\n");
        return;
    }

    fwrite(&totalEmigrantes, sizeof(int), 1, f);
    fwrite(lista, sizeof(Emigrante), totalEmigrantes, f);

    fclose(f);
    printf("Datos guardados correctamente.\n");
}

/* ----------------- VALIDACIONES ----------------- */

int leerEnteroEnRango(const char *mensaje, int min, int max)
{
    int valor;
    int leidos;

    do
    {
        printf("%s", mensaje);
        leidos = scanf("%d", &valor);
        limpiarBuffer();

        if (leidos != 1 || valor < min || valor > max)
            printf("Valor invalido. Debe estar entre %d y %d.\n", min, max);

    } while (leidos != 1 || valor < min || valor > max);

    return valor;
}

char leerGenero()
{
    char g;

    do
    {
        printf("Genero (M/F/O): ");
        scanf(" %c", &g);
        limpiarBuffer();
        g = (char)toupper(g);

        if (g != 'M' && g != 'F' && g != 'O')
            printf("Genero invalido. Use M, F u O.\n");

    } while (g != 'M' && g != 'F' && g != 'O');

    return g;
}

/* ----------------- FUNCIONES PRINCIPALES ----------------- */

void registrarEmigrante()
{
    if (totalEmigrantes >= MAX_EMIGRANTES)
    {
        printf("No se pueden registrar mas emigrantes.\n");
        return;
    }

    Emigrante e;

    printf("\n--- Registro de nuevo emigrante ---\n");

    printf("Nombre: ");
    fgets(e.nombre, sizeof(e.nombre), stdin);
    e.nombre[strcspn(e.nombre, "\n")] = '\0';

    e.edad = leerEnteroEnRango("Edad (0-120): ", 0, 120);
    e.genero = leerGenero();

    printf("Pais de destino: ");
    fgets(e.destino, sizeof(e.destino), stdin);
    e.destino[strcspn(e.destino, "\n")] = '\0';

    printf("Motivo de emigracion: ");
    fgets(e.motivo, sizeof(e.motivo), stdin);
    e.motivo[strcspn(e.motivo, "\n")] = '\0';

    e.anioSalida = leerEnteroEnRango("Anio de salida (1950-2100): ", 1950, 2100);

    printf("Nivel educativo: ");
    fgets(e.nivelEducativo, sizeof(e.nivelEducativo), stdin);
    e.nivelEducativo[strcspn(e.nivelEducativo, "\n")] = '\0';

    lista[totalEmigrantes] = e;
    totalEmigrantes++;

    printf("\nEmigrante registrado correctamente.\n");
}

void listarEmigrantes()
{
    if (totalEmigrantes == 0)
    {
        printf("\nNo hay emigrantes registrados.\n");
        return;
    }

    printf("\n--- Lista de emigrantes ---\n");

    for (int i = 0; i < totalEmigrantes; i++)
    {
        Emigrante e = lista[i];

        printf("\nRegistro #%d\n", i + 1);
        printf("Nombre          : %s\n", e.nombre);
        printf("Edad            : %d\n", e.edad);
        printf("Genero          : %c\n", e.genero);
        printf("Destino         : %s\n", e.destino);
        printf("Motivo          : %s\n", e.motivo);
        printf("Anio de salida  : %d\n", e.anioSalida);
        printf("Nivel educativo : %s\n", e.nivelEducativo);
    }
}

void buscarPorDestino()
{
    if (totalEmigrantes == 0)
    {
        printf("\nNo hay emigrantes registrados.\n");
        return;
    }

    char destinoBuscado[40];
    int encontrados = 0;

    printf("\nDestino a buscar: ");
    fgets(destinoBuscado, sizeof(destinoBuscado), stdin);
    destinoBuscado[strcspn(destinoBuscado, "\n")] = '\0';

    printf("\n--- Resultados para destino \"%s\" ---\n", destinoBuscado);

    for (int i = 0; i < totalEmigrantes; i++)
    {
        if (strcasecmp(lista[i].destino, destinoBuscado) == 0)
        {
            Emigrante e = lista[i];

            printf("\nNombre          : %s\n", e.nombre);
            printf("Edad            : %d\n", e.edad);
            printf("Genero          : %c\n", e.genero);
            printf("Destino         : %s\n", e.destino);
            printf("Motivo          : %s\n", e.motivo);
            printf("Anio de salida  : %d\n", e.anioSalida);
            printf("Nivel educativo : %s\n", e.nivelEducativo);

            encontrados++;
        }
    }

    if (encontrados == 0)
        printf("No se encontraron emigrantes con ese destino.\n");
    else
        printf("\nTotal encontrados: %d\n", encontrados);
}

void buscarPorAnio()
{
    if (totalEmigrantes == 0)
    {
        printf("\nNo hay emigrantes registrados.\n");
        return;
    }

    int anio = leerEnteroEnRango("\nAnio de salida a buscar: ", 1950, 2100);
    int encontrados = 0;

    printf("\n--- Emigrantes del anio %d ---\n", anio);

    for (int i = 0; i < totalEmigrantes; i++)
    {
        if (lista[i].anioSalida == anio)
        {
            Emigrante e = lista[i];

            printf("\nNombre          : %s\n", e.nombre);
            printf("Edad            : %d\n", e.edad);
            printf("Genero          : %c\n", e.genero);
            printf("Destino         : %s\n", e.destino);
            printf("Motivo          : %s\n", e.motivo);
            printf("Nivel educativo : %s\n", e.nivelEducativo);

            encontrados++;
        }
    }

    if (encontrados == 0)
        printf("No se encontraron emigrantes en ese anio.\n");
    else
        printf("\nTotal encontrados: %d\n", encontrados);
}

/* ----------------- ESTADÍSTICAS ----------------- */

float calcularPromedioEdad()
{
    if (totalEmigrantes == 0)
        return 0.0f;

    int suma = 0;

    for (int i = 0; i < totalEmigrantes; i++)
        suma += lista[i].edad;

    return (float)suma / totalEmigrantes;
}

void contarGenero(int *m, int *f, int *o)
{
    *m = *f = *o = 0;

    for (int i = 0; i < totalEmigrantes; i++)
    {
        switch (lista[i].genero)
        {
            case 'M': (*m)++; break;
            case 'F': (*f)++; break;
            case 'O': (*o)++; break;
        }
    }
}

void destinoMasFrecuente(char *destinoOut, size_t tamDestinoOut)
{
    int max = 0;
    destinoOut[0] = '\0';

    for (int i = 0; i < totalEmigrantes; i++)
    {
        int conteo = 0;

        for (int j = 0; j < totalEmigrantes; j++)
            if (strcasecmp(lista[i].destino, lista[j].destino) == 0)
                conteo++;

        if (conteo > max)
        {
            max = conteo;
            strncpy(destinoOut, lista[i].destino, tamDestinoOut);
            destinoOut[tamDestinoOut - 1] = '\0';
        }
    }
}

void motivoMasFrecuente(char *motivoOut, size_t tamMotivoOut)
{
    int max = 0;
    motivoOut[0] = '\0';

    for (int i = 0; i < totalEmigrantes; i++)
    {
        int conteo = 0;

        for (int j = 0; j < totalEmigrantes; j++)
            if (strcasecmp(lista[i].motivo, lista[j].motivo) == 0)
                conteo++;

        if (conteo > max)
        {
            max = conteo;
            strncpy(motivoOut, lista[i].motivo, tamMotivoOut);
            motivoOut[tamMotivoOut - 1] = '\0';
        }
    }
}

void graficaDestinos()
{
    if (totalEmigrantes == 0)
    {
        printf("\nNo hay datos para mostrar grafica.\n");
        return;
    }

    printf("\n--- Grafica simple por destino ---\n");

    for (int i = 0; i < totalEmigrantes; i++)
    {
        int yaMostrado = 0;

        for (int k = 0; k < i; k++)
            if (strcasecmp(lista[i].destino, lista[k].destino) == 0)
                yaMostrado = 1;

        if (yaMostrado)
            continue;

        int conteo = 0;

        for (int j = 0; j < totalEmigrantes; j++)
            if (strcasecmp(lista[i].destino, lista[j].destino) == 0)
                conteo++;

        printf("%-15s | ", lista[i].destino);

        for (int b = 0; b < conteo; b++)
            printf("#");

        printf(" (%d)\n", conteo);
    }
}

void estadisticasGenerales()
{
    if (totalEmigrantes == 0)
    {
        printf("\nNo hay datos para generar estadisticas.\n");
        return;
    }

    printf("\n--- Estadisticas generales ---\n");
    printf("Total de emigrantes: %d\n", totalEmigrantes);

    float promedioEdad = calcularPromedioEdad();
    printf("Promedio de edad   : %.2f\n", promedioEdad);

    int m, f, o;
    contarGenero(&m, &f, &o);

    printf("Por genero:\n");
    printf("  Masculino (M): %d\n", m);
    printf("  Femenino  (F): %d\n", f);
    printf("  Otro      (O): %d\n", o);

    char destinoFrecuente[40];
    char motivoFrecuente[60];

    destinoMasFrecuente(destinoFrecuente, sizeof(destinoFrecuente));
    motivoMasFrecuente(motivoFrecuente, sizeof(motivoFrecuente));

    printf("Destino mas frecuente: %s\n", destinoFrecuente);
    printf("Motivo mas frecuente : %s\n", motivoFrecuente);

    graficaDestinos();
}

/* ----------------- MENU ----------------- */

void mostrarMenu()
{
    printf("\n========================================\n");
    printf(" SEEN - Sistema Estadistico de Emigracion Nacional\n");
    printf("========================================\n");
    printf("1. Registrar emigrante\n");
    printf("2. Listar emigrantes\n");
    printf("3. Buscar por destino\n");
    printf("4. Buscar por anio de salida\n");
    printf("5. Estadisticas generales\n");
    printf("6. Guardar datos en archivo\n");
    printf("7. Cargar datos desde archivo\n");
    printf("0. Salir\n");
    printf("Seleccione una opcion: ");
}

int main()
{
    int opcion;

    cargarDesdeArchivo();

    do
    {
        mostrarMenu();

        if (scanf("%d", &opcion) != 1)
        {
            limpiarBuffer();
            opcion = -1;
        }

        limpiarBuffer();

        switch (opcion)
        {
            case 1:
                registrarEmigrante();
                pausar();
                break;

            case 2:
                listarEmigrantes();
                pausar();
                break;

            case 3:
                buscarPorDestino();
                pausar();
                break;

            case 4:
                buscarPorAnio();
                pausar();
                break;

            case 5:
                estadisticasGenerales();
                pausar();
                break;

            case 6:
                guardarEnArchivo();
                pausar();
                break;

            case 7:
                cargarDesdeArchivo();
                printf("Datos cargados (si el archivo existia).\n");
                pausar();
                break;

            case 0:
                printf("\nSaliendo del sistema...\n");
                break;

            default:
                printf("Opcion invalida.\n");
                pausar();
                break;
        }

    } while (opcion != 0);

    return 0;
}
