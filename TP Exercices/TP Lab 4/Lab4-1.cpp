#include <iostream>



void DisplayReverse(int n) {
    if (n % 10 == 0) {
        if (n % 2 == 0) {
            std::cout << n << std::endl;
        }
    } else {
        if ( (n % 10) % 2 == 0) {
            std::cout << n / 10 << "->" << std::endl;
        }
        DisplayReverse(n / 10);
    }
}

int BinaryToDecimal(int n) {
    if (n <= 0) {
        return 0;
    } else {
        return 2 * (BinaryToDecimal(n / 10) ) + n % 10;
    }
}

int GCD(int A,int B){
    if (A < 0) {
        A = -A;
    }
    if ( B <0 ) {
        B = -B;
    }
    if (A == B) {
        return A;
    } else {
        if ( A > B) {
            return GCD(A-B,B);
        } else {
            return GCD(A,B-A);
        }
    }
}

int GCD2(int A, int B) {
    if (B == 0) {
        return A;
    } else {
        return GCD(B, A % B);
    }
}

int LCM(int A, int B) {
    if (A < 0) {
        A = -A;
    }

    if (B < 0) {
        B = -B;
    }

    if (A == 0 || B == 0) {
        return 0;
    }

    return (A / GCD(A, B)) * B;
}
