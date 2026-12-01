void bubble_sort(int A[], int n) {
    for(int i = 0;  i <= n - 1; i++) {
        for(int j = n - 1; j > i; j--) {
            if(A[j] < A[j - 1]) {
                int aux = A[j];
                A[j] = A[j - 1];
                A[j - 1] = aux;
            }
        }
    }
}