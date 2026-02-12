#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void error(const char* error_message) {
    fprintf(stderr, "\033[1;31mError:\033[0m %s\n", error_message);
    exit(EXIT_FAILURE);
}

void read_platform_profile() {

    FILE* fp = fopen("/sys/firmware/acpi/platform_profile", "r");

    if(!fp) {error("cannot open file");}

    char profile[128];
    fgets(profile, 128, fp);
    profile[strlen(profile) - 1] = '\0';
    printf("%s\n", profile);

    fclose(fp);

    exit(EXIT_SUCCESS);

}

void write_platform_profile(char* argv[]) {
    
    if(strcmp(argv[1], "performance") == 0 || strcmp(argv[1], "low-power") == 0 || strcmp(argv[1], "balanced") == 0){
        FILE* fp = fopen("/sys/firmware/acpi/platform_profile", "w");
        if(!fp){error("cannot open file. Are you sudo?");}
        fprintf(fp, argv[1]);
        fclose(fp);
    }

    else {
        error("not a valid platform profile");
    }
}

int main(int argc, char* argv[]) {

    if(argc == 1) {
        read_platform_profile();
    }
    
    if(argc == 2) {
        write_platform_profile(argv);
        read_platform_profile();
    }

    else {
        error("too many arguments");
    }
}
