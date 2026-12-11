#include <stdio.h>

typedef union {
    float temperature;
    float rainfall;
    float windSpeed;
} WeatherData;

typedef enum {
    TEMPERATURE = 1,
    RAINFALL = 2,
    WIND_SPEED = 3
} WeatherType;

static void printWeather(WeatherType type, const WeatherData *data)
{
    switch (type) {
    case TEMPERATURE:
        printf("Temperature: %.2f degrees Celsius\n", data->temperature);
        break;
    case RAINFALL:
        printf("Rainfall: %.2f mm\n", data->rainfall);
        break;
    case WIND_SPEED:
        printf("Wind speed: %.2f km/h\n", data->windSpeed);
        break;
    }
}

int main(void)
{
    WeatherData data;
    WeatherType type;
    int choice;
    float value;

    printf("Weather station\n");
    printf("1. Temperature\n");
    printf("2. Rainfall\n");
    printf("3. Wind speed\n");
    printf("Choose measurement type: ");

    if (scanf("%d", &choice) != 1) {
        printf("Error: invalid choice.\n");
        return 1;
    }

    if (choice < 1 || choice > 3) {
        printf("Error: invalid measurement type.\n");
        return 1;
    }

    type = (WeatherType)choice;

    printf("Enter value: ");
    if (scanf("%f", &value) != 1) {
        printf("Error: value must be a number.\n");
        return 1;
    }

    switch (type) {
    case TEMPERATURE:
        data.temperature = value;
        break;
    case RAINFALL:
        data.rainfall = value;
        break;
    case WIND_SPEED:
        data.windSpeed = value;
        break;
    }

    printWeather(type, &data);
    return 0;
}
