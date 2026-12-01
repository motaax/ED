void bubble_sort2(int A[], int n) {
    for(int i = 0;  i <= n - 2; i++) {
        bool trocou = false;
        for(int j = 0; j > i; j++) {
            if(A[j] < A[j - 1]) {
                int aux = A[j];
                A[j] = A[j - 1];
                A[j - 1] = aux;
                trocou = true;
            }
        }

        if(!trocou) break;
    }
}