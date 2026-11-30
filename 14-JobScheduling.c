    #include <stdio.h>
    #include <stdlib.h>


    void sort(int **arr, int n){
        for (int i = 0; i < n-1; i++){
            for (int j = 0; j < n-i-1; j++){
                if (arr[j][1] > arr[j+1][1]){
                    int *tmp = arr[j];
                    arr[j] = arr[j+1];
                    arr[j+1] = tmp;
                }
            }
        }
    }

    int main(){
        int n;
        scanf("%d", &n);

        int **arr;
        arr = malloc(n * sizeof(int*));
        for (int i = 0; i < n; i++){
            arr[i] = malloc(2 * sizeof(int));
            scanf("%d %d", &arr[i][0], &arr[i][1]);
        }

        sort(arr, n);

        int* res[n];
        int cnt = 0;
        int last = -1;
        for (int i = 0; i < n; i++){
            if (arr[i][0] < last) continue;
            res[cnt++] = arr[i];
            last = arr[i][1];
        }

        printf("%d\n", cnt);
        for (int i = 0; i < cnt; i++){
            printf("%d %d\n", res[i][0], res[i][1]);
        }

        return 0;
    }