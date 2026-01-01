#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include "kv-store.h"

int clearDirectoryContents(const char *directory) {
    
    struct dirent *entry;
    DIR *dir = opendir(directory);
    if (dir == NULL) {
        perror("Could not open directory");
        return -1;
    }

    char path[1024];
    struct stat st;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        snprintf(path, sizeof(path), "%s/%s", directory, entry->d_name);

        if (stat(path, &st) == 0) {
            if (S_ISDIR(st.st_mode)) {
                clearDirectoryContents(path);
                rmdir(path);
            } else {
                remove(path);
            }
        }
    }

    closedir(dir);
    return 0;
}

int directory_exists(){
    struct stat info;
    char *path = "Storage/";

    // Check if the path exists and is a directory
    if (stat(path, &info) == 0 && S_ISDIR(info.st_mode)) {
        return 1;  // It is a directory
    }
    return 0;  // It is not a directory or does not exist
}

int destroy(){
    
    printf("Initializing the key-value1-value2-value3 item service.\n");
    
    const char *directoryName = "Storage";
    struct stat st;

    if(stat(directoryName, &st) == 0 && S_ISDIR(st.st_mode)){
        if (clearDirectoryContents(directoryName) != 0) {
            perror("Error deleting directory contents");
            return -1;
        }
    } else{
        if (mkdir(directoryName, 0777) != 0) {
          perror("Error creating directory");
          return -1;
      }
    }
    return 0;
}

int set_value(int key, char *value1, int N_value2, double *V_value2, struct Coord value3){
    
    FILE *file;
    char key_str[12];
    char filePath[32];
    
    if(directory_exists() == 0){
        destroy();
    }
    
    if(exist(key) == 1){
        perror("An element with this key already exists");
        return -1;
    }

    if(N_value2 < 1 || N_value2 > 32){
        perror("N_value2 must be between 1 and 32");
        return -1;
    }

    sprintf(key_str, "%d", key);
    sprintf(filePath, "Storage/%s", key_str);
    
    file = fopen(filePath, "w");

    if(file == NULL){
        perror("Error creating file");
        return -1;
    }
    
    fprintf(file, "Key: %d\n", key);
    fprintf(file, "Value1: %s\n", value1);
    fprintf(file, "V_value2: ");
    for (int i = 0; i < N_value2; i++) {
        fprintf(file, "%lf ", V_value2[i]);
    }
    fprintf(file, "\n");
    fprintf(file, "Value3: (%d, %d)\n", value3.x, value3.y);

    fclose(file);
    return 0;
}

int get_value(int key, char *value1, int *N_value2, double *V_value2, struct Coord *value3) {
    
    char filePath[32];
    FILE *file;
    char buffer[512];

    sprintf(filePath, "Storage/%d", key);
    
    if(directory_exists() == 0){
        destroy();
    }
    
    file = fopen(filePath, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    *N_value2 = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (strncmp(buffer, "Value1:", 7) == 0) {
            sscanf(buffer + 8, "%256[^\n]", value1); //256 for null terminator
        } 
        else if (strncmp(buffer, "V_value2:", 9) == 0) {
            char *ptr = buffer + 10;
            while (*ptr && *N_value2 < 32) {
                double val;
                int read_chars;
                if (sscanf(ptr, "%lf%n", &val, &read_chars) == 1) {
                    V_value2[*N_value2] = val;
                    (*N_value2)++;
                    ptr += read_chars;
                } else {
                    break;
                }
                while (*ptr == ' ') {
                    ptr++;
                }
            }
        } 
        else if (strncmp(buffer, "Value3:", 7) == 0) {
            sscanf(buffer, "Value3: (%d, %d)", &value3->x, &value3->y);
        }
    }

    fclose(file);
    return 0;
}

int modify_value(int key, char *value1, int N_value2, double *V_value2, struct Coord value3){
    
    int result;
    
    if(directory_exists() == 0){
        destroy();
    }

    if(exist(key) == 0){
        perror("Cannot modify as no element with this key exists");
        return -1;
    }
    if(N_value2 < 1 || N_value2 > 32){
        perror("N_value2 must be between 1 and 32");
        return -1;
    }

    delete_key(key);
    result = set_value(key, value1, N_value2, V_value2, value3);

    return result;
}

int delete_key(int key){
    
    char key_str[12];
    char filePath[32];

    sprintf(key_str, "%d", key);
    sprintf(filePath, "Storage/%s", key_str);
    
    if(directory_exists() == 0){
        destroy();
    }
    
    if(exist(key) == 0){
        perror("Could not delete element as it does not exist");
        return -1;
    }
    
    if(remove(filePath) != 0){
        perror("Error deleting element");
        return -1;
    }
    
    return 0;
}

int exist(int key){
    
    char *path = "Storage/";
    char key_str[12];
    sprintf(key_str, "%d", key);
    
    if(directory_exists() == 0){
        destroy();
    }
    
    DIR *dir = opendir(path);
    if (dir == NULL){
        perror("Could not open directory");
        return -1;
    }

    struct dirent *entry;
    int found = 0;
    
    while((entry = readdir(dir)) != NULL){
        if(strcmp(entry->d_name, key_str) == 0){
            found = 1;
            break;
        }
    }

    closedir(dir);
    return found;
}

