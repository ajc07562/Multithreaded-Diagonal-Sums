#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include "proj4.h"


/**
 * The infoThread struct encloses necessary information for threads
 * to calculate diagonal sums.
 * unsigned int last: the last row that the thread is responsible for
 * unsigned int beginning: the first row that the thread is responsible for
 * unsigned long targetSum: the targetSum each thread looks for
 * grid * inGrid: pointer to the input grid
 * grid * result: pointer to the resulting output grid
 */
typedef struct {
    unsigned int beginning;
    unsigned long targetSum;
    unsigned int last;
    grid * inGrid;
    grid * result;
} infoThread;


/**
 * Accepted intputs:
 *
 * grid * g: pointer to the grid
 * char * fileName: pointer to the file that is to be opened and initialized
 */
void initializeGrid(grid *g, char * fileName) {
    FILE * fileCurrent = fopen(fileName, "r");

    char buffer[7000];
    if (fgets(buffer, sizeof(buffer), fileCurrent) == NULL) {

        fclose(fileCurrent);
        exit(EXIT_FAILURE);
    }

    unsigned int n = 0;
    while (buffer[n] != '\n' && buffer[n] != '\0') {
        n++;
    }
    buffer[n] = '\0';

    g->n = n;
    g->p = malloc(g->n * sizeof(unsigned char *));

    for (unsigned int i = 0; g->n > i; i++) {
        g->p[i] = malloc(g->n * sizeof(unsigned char));


        if (i > 0 && fgets(buffer, sizeof(buffer), fileCurrent) == NULL) {
            fclose(fileCurrent);
            exit(EXIT_FAILURE);
        }

        for (unsigned int j = 0; g->n > j; j++) {
            g->p[i][j] = buffer[j] - '0';
        }
    }

    fclose(fileCurrent);
}


/**
 * The findDiagonals() function is used to compute left and right diagonal sums
 * of the grid when one thread of execution is being used.
 *
 * Accepted inputs:
 * grid * inGrid: pointer to the input grid
 * unsigned long s: the target sum to be searched for
 * grid * result:points to the output grid
 * unsigned int beginning: the first row
 * unsigned int last: the last row
 */
void findDiagonals(grid * inGrid, unsigned long target, grid * result, unsigned int beginning, unsigned int last) {
    unsigned int k = inGrid->n;

    for (unsigned int i = beginning; last >= i; i++) {
        for (unsigned int j = 0; k > j; j++) {
            unsigned long currentSum = 0;
            unsigned int count = 0;

            // right
            while (count + i < k && target >= currentSum && k > count + j) {
                currentSum = currentSum + inGrid->p[i + count][j + count];

                if (currentSum == target) {
                    for (unsigned int r = 0; r <= count; r++) {
                        result->p[i + r][j + r] = inGrid->p[i + r][j + r];
                    }
                }
                count++;
            }

            // left
            currentSum = 0;
            count = 0;
            while (count + i < k && target >= currentSum && j >= count) {

                unsigned int rows = i + count;
                unsigned int columns = j - count;
                currentSum = currentSum + inGrid->p[rows][columns];
                if (currentSum == target) {
                    for (unsigned int r = 0; r <= count; r++) {
                        unsigned char *resultGrid = result->p[i + r];
                        unsigned char *inputGrid = inGrid->p[i + r];
                        resultGrid[j - r] = inputGrid[j - r];
                    }
                }
                count++;
            }
        }
    }
}


void * useThread(void * args) {
    infoThread * task = (infoThread *)args;
    findDiagonals(task->inGrid, task->targetSum, task->result, task->beginning, task->last);
    pthread_exit(NULL);
}

/**
 * Accepted inputs:
 *
 * grid * input: points to the input grid
 * unsigned long s: the target sum to be searched
 * grid * output: the output grid after sums
 * int t: number of threads
 */
void diagonalSums(grid * input, unsigned long s, grid * output, int t) {
    unsigned int q = input->n;
    output->n = q;
    output->p = malloc(q * sizeof(unsigned char *));


    for (unsigned int i = 0; q > i; i++) {
        output->p[i] = calloc(q, sizeof(unsigned char));

    }

    if (t == 1) {
        findDiagonals(input, s, output, 0, q - 1);
    } else {
        pthread_t runningThreads[t];
        infoThread execInfo[t];

        grid tempGrid[t];
        for (int i = 0; t > i; i++) {
            tempGrid[i].n = q;
            tempGrid[i].p = malloc(q * sizeof(unsigned char *));
            for (unsigned int j = 0; q > j; j++) {
                tempGrid[i].p[j] = calloc(q, sizeof(unsigned char));
            }

            execInfo[i].inGrid = input;
            execInfo[i].result = &tempGrid[i];
            execInfo[i].targetSum = s;
            execInfo[i].beginning = (q / t) * i;

            if (i == t - 1) {
                execInfo[i].last = q - 1;
            } else {
                execInfo[i].last = (i + 1) * (q / t) - 1;
            }

            pthread_create(&runningThreads[i], NULL, useThread, &execInfo[i]);
        }

        for (int i = 0; t > i; i++) {
            pthread_join(runningThreads[i], NULL);
        }

        for (int w = 0; t > w; w++) {
            for (unsigned int i = 0; q > i; i++) {
                unsigned char *outRow = output->p[i];
                unsigned char *temporaryRow = tempGrid[w].p[i];
                for (unsigned int j = 0; q > j; j++) {
                    if (temporaryRow[j] != 0) {
                        outRow[j] = temporaryRow[j];
                    }
                }
            }
        }

        for (int i = 0; t > i; i++) {
            for (unsigned int j = 0; q > j; j++) {
                free(tempGrid[i].p[j]);
            }
            free(tempGrid[i].p);
        }
    }
}

/**
 * Accepted inputs:
 *
 * grid * g: points to the grid
 * char * fileName: pointer to the name of a file to write the result inside
 */
void writeGrid(grid * g, char *fileName) {
    FILE * fileCurrent = fopen(fileName, "w");

    for (unsigned int i = 0; g->n > i; i++) {
        for (unsigned int j = 0; g->n > j; j++) {

            if (g->p[i][j] == 0) {
                fprintf(fileCurrent, "0");
            } else {
                fprintf(fileCurrent, "%d", g->p[i][j]);
            }

        }
        fprintf(fileCurrent, "\n");
    }
    fclose(fileCurrent);
}

/**
 * Accepted inputs:
 *
 * grid * g: pointer to the grid
 */
void freeGrid(grid * g) {
    unsigned int i = 0;
    while (g->n > i) {
        free(g->p[i]);
        i++;
    }
    free(g->p);
}
