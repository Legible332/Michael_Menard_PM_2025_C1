/******************************************************************************/
/*           Programación para mecatrónicos                                   */
/*  Nombre:    MIchael Sebastian Menard Vargas                                */
/*  Matricula: 2025-0523                                                      */
/*  Seccion:   Sabados                                                        */
/*  Practica:  Practica 1s                                                    */
/*  Fecha:     22/11/2025                                                     */                       
/* Link Practica: https://github.com/Legible332/Michael_Menard_PM_2025_C1     */
/******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Guarda los datos que llegan del API
typedef struct
{
    char *data;
    size_t size;
} Memory;

// Guarda en memoria lo que descarga el API
static size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp)
{
    size_t total = size * nmemb;
    Memory *mem = (Memory *) userp;

    char *ptr = realloc(mem->data, mem->size + total + 1);
    if (!ptr)
    {
        printf("Error de memoria\n");
        return 0;
    }

    mem->data = ptr;
    memcpy(mem->data + mem->size, contents, total);
    mem->size += total;
    mem->data[mem->size] = '\0';

    return total;
}

// Busca la velocidad del viento dentro del JSON
double obtener_viento(const char *json)
{
    const char *p = strstr(json, "\"windspeed\"");
    if (!p) return -1;

    double viento;
    sscanf(p, "\"windspeed\": %lf", &viento);
    return viento;
}

// Busca la radiación (toma el último valor del arreglo)
double obtener_radiacion(const char *json)
{
    const char *p = strstr(json, "\"shortwave_radiation\"");
    if (!p) return -1;

    const char *inicio = strchr(p, '[');
    const char *fin = strchr(p, ']');
    if (!inicio || !fin) return -1;

    int len = fin - inicio - 1;
    char *temp = malloc(len + 1);

    strncpy(temp, inicio + 1, len);
    temp[len] = '\0';

    char *ultimo = strrchr(temp, ',');
    if (ultimo)
        ultimo++;
    else
        ultimo = temp;

    double rad;
    sscanf(ultimo, "%lf", &rad);

    free(temp);
    return rad;
}

// Según la radiación devuelve ángulo recomendado
double inclinacion_optima(double rad)
{
    if (rad < 200) return 40;
    if (rad <= 600) return 25;
    return 10;
}

int main(int argc, char *argv[])
{
    if (argc < 5)
    {
        printf("Uso: %s <lat> <lon> <N> <P_wp> [P_real]\n", argv[0]);
        return 1;
    }

    // Variables del usuario
    double lat = atof(argv[1]);
    double lon = atof(argv[2]);
    int N = atoi(argv[3]);
    double P_wp = atof(argv[4]);
    int tiene_real = (argc >= 6);
    double P_real = tiene_real ? atof(argv[5]) : 0;

    // Crea la URL del API
    char url[300];
    snprintf(url, sizeof(url),
        "https://api.open-meteo.com/v1/forecast?"
        "latitude=%.2f&longitude=%.2f&current_weather=true&hourly=shortwave_radiation",
        lat, lon
    );

    // Descarga datos del API
    CURL *curl = curl_easy_init();
    if (!curl)
    {
        printf("Error iniciando CURL\n");
        return 1;
    }

    Memory respuesta;
    respuesta.data = malloc(1);
    respuesta.size = 0;

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &respuesta);

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK)
    {
        printf("Error de conexión\n");
        return 1;
    }

    curl_easy_cleanup(curl);

    // Obtiene datos del clima
    double viento = obtener_viento(respuesta.data);
    double rad = obtener_radiacion(respuesta.data);

    if (viento < 0 || rad < 0)
    {
        printf("Error leyendo datos del API\n");
        return 1;
    }

    // Calcula inclinación
    double inc_opt = inclinacion_optima(rad);
    double inc_final = inc_opt;
    int alerta_viento = 0;

    // Si hay mucho viento baja los paneles
    if (viento > 50)
    {
        inc_final = 0;
        alerta_viento = 1;
    }

    // Calcula potencia teórica
    double factor_irradiancia = rad / 1000.0;
    double factor_inclinacion = (inc_final == 0) ? 0.7 : 1.0;

    double P_teo = N * P_wp * factor_irradiancia * factor_inclinacion / 1000.0;

    // Si se dio potencia real se calcula rendimiento
    double rendimiento = 0;
    const char *diag = "N/A";

    if (tiene_real && P_teo > 0)
    {
        rendimiento = (P_real / P_teo) * 100;

        if (rendimiento < 70) diag = "Producción muy baja";
        else if (rendimiento < 90) diag = "Producción aceptable";
        else diag = "Producción normal";
    }

    // Muestra el reporte
    printf("\n=========== SOLARPARK REPORT ===========\n");
    printf("Ubicación: %.2f, %.2f\n", lat, lon);
    printf("---------------------------------------\n");
    printf("Radiación: %.1f W/m²\n", rad);
    printf("Viento: %.1f km/h\n", viento);
    printf("---------------------------------------\n");
    printf("Inclinación óptima: %.1f°\n", inc_opt);
    printf("Inclinación final: %.1f°\n", inc_final);

    if (alerta_viento)
        printf("Estado: Viento fuerte\n");
    else
        printf("Estado: Normal\n");

    printf("---------------------------------------\n");
    printf("Potencia teórica: %.2f kW\n", P_teo);

    if (tiene_real)
    {
        printf("Potencia real: %.2f kW\n", P_real);
        printf("Rendimiento: %.1f %%\n", rendimiento);
        printf("Diagnóstico: %s\n", diag);
    }

    printf("========================================\n");

    free(respuesta.data);
    return 0;
}
