// #include <stdio.h>
// #include<fcntl.h>
// #include<unistd.h>
// #include<string.h>

// #define BUFFER_SIZE 1024

// int main(){
//     char buffer[BUFFER_SIZE];
//     int bytes;
//     int source = open("source.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644);
//     write(source, "Hello Puneeth\n", 14);

//     close(source);

//     source = open("source.txt", O_RDONLY);

//     if (source < 0) {
//         printf("Error opening source file");
//     }

//     int dest = open("dest.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644);
//     while((bytes = read(source, buffer, BUFFER_SIZE )) > 0){
//         write(dest, buffer, bytes);

//     }

//     close(source);
//     close(dest);
    
//     printf("Copied Sucessfully! \n");
// }



#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h> 

#define BUFFER_SIZE 1024

int main(){
    char buffer[BUFFER_SIZE];
    int bytes;

    int source = open("source.txt", O_WRONLY|O_CREAT|O_TRUNC, 0644);

    write(source, "Nigus", 5);

    close(source);

    source = open("source.txt", O_RDONLY);
    int dest = open("des.text", O_WRONLY|O_CREAT|O_TRUNC, 0644);

    while((bytes = read(source, buffer, BUFFER_SIZE)) > 0){
        write(dest, buffer, bytes);
    }
    
    close(source);
    close(dest);
    printf("Copied sucessfully!");

}

