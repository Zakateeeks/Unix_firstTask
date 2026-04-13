#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#define BLOCK_SIZE 4096


int main(int argc, char *argv[]) {
    int block_size = BLOCK_SIZE;
    int opt;
    int input_file, output_file;
    char *buf;
    ssize_t bytes_read;
    off_t total_size = 0;
    off_t hole_size = 0;

    while ((opt = getopt(argc, argv, "b:")) != -1 ) {
        switch (opt)
        {
        case 'b':
            block_size = atoi(optarg);
            if (block_size <= 0) {
                fprintf(stderr, "Неправильный размер блока: %s\n", optarg);
                return 1;
            }
            break;
        
        default:
            fprintf(stderr, "Порядок ввода: %s [-b blocksize] [in_file] [out_file]", argv[0]);
            break;
        }
    }

    int remaining = argc - optind;
    
    if (remaining == 1) {
            input_file = STDIN_FILENO;
            output_file = open(argv[optind], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (output_file < 0) {
                perror("Ошибка открытия файла ");
                return 1;
            }
    } else if (remaining == 2){
        input_file = open(argv[optind], O_RDONLY);
        if (input_file < 0) {
            perror("Ошбика открытия файла для чтения");
            return 1;
        }
        output_file = open(argv[optind + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (output_file < 0) {
            perror("Ошибка открытия файла для записи");
            return 1;
        }

    } else {
        fprintf(stderr, "Порядок ввода: %s [-b blocksize] [in_file] [out_file]", argv[0]);
        return 1;
    }
    
    buf = malloc(block_size);

    if (!buf) {
        perror("malloc");
        return 1;
    }

    while ((bytes_read = read(input_file, buf, block_size)) > 0) {
        total_size += bytes_read;

        int all_zero = 1;
        int i;
        for (i = 0; i < bytes_read; i++) {
            if (buf[i]!= 0) {
                all_zero = 0;
                break;
            }
        }
        if (all_zero) {
            hole_size += bytes_read;
        } else {
            if (hole_size > 0) {
                lseek(output_file, hole_size, SEEK_CUR);
                hole_size = 0;
            }
            if (write(output_file, buf, bytes_read) != bytes_read) {
                perror("Ошибка записи");
                free(buf);
                return 1;
            }
        }
    }
    
    if (bytes_read < 0) {
        perror("Ошибка чтения:");
        free(buf);
        return 1;
    }

    if (hole_size > 0) {
        ftruncate(output_file, total_size);
    }

    free(buf);

    if (input_file != STDIN_FILENO)
        close(input_file);
    close(output_file);

    return 0;
}
