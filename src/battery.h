#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define BATTERY_CAPACITY_LOCATION "/sys/class/power_supply/BAT0/capacity"
#define BATTERY_STATUS_LOCATION "/sys/class/power_supply/BAT0/status"

int getBatteryCapacity() {

  FILE* fp;

  fp = fopen(BATTERY_CAPACITY_LOCATION, "r");

  if (fp == NULL) {
    return -1;
  }
  int capacity;

  fscanf(fp, "%d", &capacity);
  fclose(fp);
  return capacity;
  
}

bool batteryIsCharging() {
  FILE* fp;
  fp = fopen(BATTERY_STATUS_LOCATION, "r");

  if (fp == NULL) return false;

  char buff[1024];
  fscanf(fp, "%s", &buff);
  fclose(fp);

  return (strcmp(buff, "Charging") == 0);
}
