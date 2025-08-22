#include <stdio.h>

int main() {
    int n, m, i, j, k;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resources: ");
    scanf("%d", &m);

    int alloc[n][m], max[n][m], avail[m];
    int need[n][m], f[n], ans[n], ind = 0;

    printf("Enter Allocation Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            scanf("%d", &alloc[i][j]);
        }
    }

    printf("Enter Max Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    printf("Enter Available Resources:\n");
    for (i = 0; i < m; i++) {
        scanf("%d", &avail[i]);
    }

    // Calculate Need Matrix
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    // -------- Resource Request Simulation --------
    int reqP;  // process making request
    printf("\nEnter process number making request (0-%d): ", n - 1);
    scanf("%d", &reqP);

    int req[m];
    printf("Enter request for each resource: ");
    for (i = 0; i < m; i++) {
        scanf("%d", &req[i]);
    }

    // Step 1: Check if request <= need
    for (i = 0; i < m; i++) {
        if (req[i] > need[reqP][i]) {
            printf("\nError: Process has exceeded its maximum claim.\n");
            return 0;
        }
    }

    // Step 2: Check if request <= available
    for (i = 0; i < m; i++) {
        if (req[i] > avail[i]) {
            printf("\nResources not available. Process must wait.\n");
            return 0;
        }
    }

    // Step 3: Pretend to allocate resources
    for (i = 0; i < m; i++) {
        avail[i] -= req[i];
        alloc[reqP][i] += req[i];
        need[reqP][i] -= req[i];
    }

    // Step 4: Safety Algorithm
    for (k = 0; k < n; k++) f[k] = 0;
    ind = 0;
    for (k = 0; k < n; k++) {
        for (i = 0; i < n; i++) {
            if (f[i] == 0) {
                int flag = 0;
                for (j = 0; j < m; j++) {
                    if (need[i][j] > avail[j]) {
                        flag = 1;
                        break;
                    }
                }
                if (flag == 0) {
                    ans[ind++] = i;
                    for (int y = 0; y < m; y++) {
                        avail[y] += alloc[i][y];
                    }
                    f[i] = 1;
                }
            }
        }
    }

    int safe = 1;
    for (i = 0; i < n; i++) {
        if (f[i] == 0) {
            safe = 0;
            break;
        }
    }

    if (safe) {
        printf("\nRequest can be granted. System is in SAFE state.\nSafe Sequence: ");
        for (i = 0; i < n - 1; i++) {
            printf("P%d -> ", ans[i]);
        }
        printf("P%d\n", ans[n - 1]);
    } else {
        printf("\nRequest CANNOT be granted. System would be in UNSAFE state.\n");
    }

    return 0;
}
