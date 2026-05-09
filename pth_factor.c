#include <stdlib.h>
#include <stdio.h>

// Function prototype
long pthFactor(long n, long p);


// Function definition
long pthFactor(long n, long p) {

    // Variable to track the number of factors in array
    // Set to 2 to account for int 1 and int n that are set outside the for loop
    int factorCount = 2;

    // Variable to track index of insertion for factors
    // Set to 1 since we push int 1 into array before the for loop
    int factorIndex = 1;

    // Loop from 2 to half the value of n
    // After n/2 the next logical factor will always be n
    // Do first loop to determine size of array
    // Having issues with realloc so I will avoid using it hence we do two loops
    // Implication:     Time complexity jumps from (n) to 0(2n)
    //                  or 0.5(n) to (n) since we are only looping till the 1/2 of n
    // Improvements:    Use realloc and loop through the factors once resizing the array
    //                  as we find more factors and push them into the array 
    for (long i = 2; i <= n / 2; i++) {

        if (n % i == 0) {
            factorCount = factorCount + 1;
        }
    }

    // Create an array of long integers with size of our factorCount variable
    long *factorsArray = (long *)calloc(factorCount, sizeof(long));

    // Integer 1 will always be the first factor, add it to the array
    factorsArray[0] = 1;

    // Second loop pushing factors into array
    for (long i = 2; i <= n / 2; i++) {

        if (n % i == 0) {
            // Push the new factor to the resized array
            factorsArray[factorIndex] = i;
            factorIndex = factorIndex + 1;
        }
    }

    // Add the integer n itself as the last factor
    factorsArray[factorCount - 1] = n;

    if (p <= factorCount) {
        return factorsArray[p - 1];
    } else {
        return 0;
    }
}