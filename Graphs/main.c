#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN(a,b) (((a)<(b))?(a):(b))
#define NODE_COUNT 4

typedef int Matrix[NODE_COUNT][NODE_COUNT];

void printMatrix(const Matrix m) {
    for (int i = 0; i < NODE_COUNT; i++) {
        for (int j = 0; j < NODE_COUNT; j++) {
            printf("%d ", m[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void randomizeWeights(Matrix m) {
    for (int i = 0; i < NODE_COUNT; i++) {
        for (int j = 0; j < NODE_COUNT; j++) {
            m[i][j] = (m[i][j] == 0) ? -1 : rand() % 90 + 10; // random int from 10 to 99
        }
    }
}

// use warshal algorithm on adjencency matrix to get all node connections
void warshal(Matrix m) {
    for (int k = 0; k < NODE_COUNT; k++) {
        for (int i = 0; i < NODE_COUNT; i++) {
            for (int j = 0; j < NODE_COUNT; j++) {
                m[i][j] = m[i][j] || (m[i][k] && m[k][j]);
            }
        }
    }
}

void floyd(Matrix m) {
    for (int k = 0; k < NODE_COUNT; k++) {
        for (int i = 0; i < NODE_COUNT; i++) {
            for (int j = 0; j < NODE_COUNT; j++) {
                if (m[i][j] == -1 || m[i][k] == -1 || m[k][j] == -1)
                    continue; // if any of these have "infinite length" / no connection, skip

                m[i][j] = MIN(m[i][j], m[i][k] + m[k][j]);
            }
        }
    }
}

int main() {
    // SRC: row num; DST: col num, so adjencencies[src][dst]
    const Matrix adjencencies = {
        {0, 0, 0, 0},
        {0, 0, 1, 1},   //   3 ---> 0
        {0, 1, 0, 0},   //  ↗ ↘
        {1, 0, 1, 0}    // 1 ←→ 2
    };
    printMatrix(adjencencies);

    // GET TRANSITIVE CLOSURES (ALL NODE CONNECTIONS)

    Matrix transCls = {0};
    // copy adjencency matrix to new to-be transitive closure matrix
    memcpy(transCls, adjencencies, sizeof(Matrix));

    // apply warshal algorithm
    warshal(transCls);
    printMatrix(transCls);


    // FIND SHORTEST PATH

    // Create random weights from adjencency matrix
    Matrix weights = {0};
    // first copy adjencencies so it is known which connections have infinite length
    // (no connection between these nodes) and for whose random weights should be generated
    memcpy(weights, adjencencies, sizeof(Matrix));

    randomizeWeights(weights);
    printf("Randomly generated weights:\n");
    printMatrix(weights);

    printf("Shortest path length betwen nodes:\n");
    floyd(weights);
    printMatrix(weights);

    return 0;
}
