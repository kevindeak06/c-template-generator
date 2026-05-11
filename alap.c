#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char id[10];       
    char filename[20]; 
    char source[500]; 
} Template;

const char* VERSION = "1.0";

Template templates[] = {
    { 
        "c",
        "main.c", 
        "#include <stdio.h>\n"
        "\n"
        "int main() {\n"
        "    printf(\"Hello World!\\n\");\n"
        "    return 0;\n"
        "}\n"
    },
    {
        "java", 
        "Main.java", 
        "public class Main {\n"
        "    public static void main(String[] args) {\n"
        "        System.out.println(\"Hello World!\");\n"
        "    }\n"
        "}\n"
    },
    {
        "py", 
        "main.py", 
        "def main():\n"
        "    print(\"Hello World!\")\n"
        "\n"
        "if __name__ == \"__main__\":\n"
        "    main()\n"
    },
    {
        "bash", 
        "main.sh", 
        "#!/bin/bash\n"
        "\n"
        "echo \"Hello World!\"\n"
    }
    
};
int num_templates = sizeof(templates) / sizeof(templates[0]);
void print_help() {
    
    printf("alap v%s\n\n", VERSION); 
    
    printf("Usage: alap <template_id> [option]\n\n");
    
    printf("Available options:\n");
    printf("  -h, --help    show this help\n");
    printf("  -v, --version show version info\n");
    printf("  --stdout      don't create source file, print result to stdout\n\n");
    
    printf("Available templates:\n");
    for(int i=0; i<num_templates;i++)
    {
        printf("%s\n",templates[i].id);
    }


}

int main(int argc, char *argv[]){
     if (argc ==1 || strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)
     {
        print_help();
        return 0;
     }
     if (strcmp(argv[1],"-v")==0 || strcmp(argv[1],"--version") == 0) {
        printf("alap v%s\n", VERSION);
        return 0;
     }

     int target_index=-1;

     for (int i = 0; i < num_templates; i++)
     {
        if(strcmp(argv[1],templates[i].id)==0)
        {
            target_index=i;
            break;
        }    
     }
     if (target_index==-1)
     {
        printf("Hiba: Ismeretlen sablon!\n");
        return 1;
     }

     if (argc >= 3&&strcmp(argv[2],"--stdout") == 0)
    {
        printf("%s",templates[target_index].source);
        return 0;
    }     
     
    FILE *f = fopen(templates[target_index].filename, "r");
    if (f!=NULL)
    {
        fclose(f);
        printf("Error: the file '%s' already exists\n",templates[target_index].filename);
        return 1;
    }
    
    f = fopen(templates[target_index].filename, "w");
    fprintf(f, "%s", templates[target_index].source);
    fclose(f);
    printf("# '%s' was created.\n",templates[target_index].filename);

    return 0;
}
