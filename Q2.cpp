/*
 * COMP1001 Computer Systems - Assessment 2, Question 2 starter code
 *
 * The scalar routines are supplied as reference implementations.
 * Complete q1_vec(), q2_vec() and q3_vec() using SIMD intrinsics.
 * Each vector routine must also process any remaining elements when N is
 * not an exact multiple of the chosen vector width.
 *
 * Example Linux compile command (AVX2 and FMA):
 * g++ -O2 -std=c++11 -mavx2 -mfma q2.cpp -o q2
 */

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <immintrin.h>

void q1(const float *A, const float *B, float *C, int N);
void q2(const float *A, const float *B, float *C, int N);
float q3(const float *A, const float *B, int N);

void q1_vec(const float *A, const float *B, float *C, int N);
void q2_vec(const float *A, const float *B, float *C, int N);
float q3_vec(const float *A, const float *B, int N);

static bool close_enough(float x, float y)
{
    const float tolerance = 1.0e-4f;
    const float scale = fmaxf(1.0f, fmaxf(fabsf(x), fabsf(y)));
    return fabsf(x - y) <= tolerance * scale;
}

int main(int argc, char *argv[])
{
    int N = 1003; // Not divisible by common SIMD widths; change to try other sizes.

    if (argc > 1) {
        char *end = NULL;
        long supplied_size = strtol(argv[1], &end, 10);
        if (end == argv[1] || *end != '\0' || supplied_size <= 0 ||
            supplied_size > 10000000) {
            std::fprintf(stderr, "Usage: %s [positive N]\n", argv[0]);
            return EXIT_FAILURE;
        }
        N = static_cast<int>(supplied_size);
    }

    float *A = static_cast<float *>(std::malloc(sizeof(float) * N));
    float *B = static_cast<float *>(std::malloc(sizeof(float) * N));
    float *C_scalar = static_cast<float *>(std::malloc(sizeof(float) * N));
    float *C_vector = static_cast<float *>(std::malloc(sizeof(float) * N));

    if (A == NULL || B == NULL || C_scalar == NULL || C_vector == NULL) {
        std::fprintf(stderr, "Could not allocate arrays.\n");
        std::free(A);
        std::free(B);
        std::free(C_scalar);
        std::free(C_vector);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < N; i++) {
        A[i] = static_cast<float>((i % 97) - 48) * 0.125f;
        B[i] = static_cast<float>((i % 53) - 26) * 0.25f;
    }

    q1(A, B, C_scalar, N);
    q1_vec(A, B, C_vector, N);
    bool q1_ok = true;
    for (int i = 0; i < N; i++) {
        if (!close_enough(C_scalar[i], C_vector[i])) {
            q1_ok = false;
            break;
        }
    }
    std::printf("q1_vec: %s\n", q1_ok ? "PASS" : "CHECK RESULTS");

    q2(A, B, C_scalar, N);
    q2_vec(A, B, C_vector, N);
    bool q2_ok = true;
    for (int i = 0; i < N; i++) {
        if (!close_enough(C_scalar[i], C_vector[i])) {
            q2_ok = false;
            break;
        }
    }
    std::printf("q2_vec: %s\n", q2_ok ? "PASS" : "CHECK RESULTS");

    float scalar_sum = q3(A, B, N);
    float vector_sum = q3_vec(A, B, N);
    std::printf("q3_vec: %s (scalar=%g, vector=%g)\n",
                close_enough(scalar_sum, vector_sum) ? "PASS" : "CHECK RESULTS",
                scalar_sum, vector_sum);

    std::free(A);
    std::free(B);
    std::free(C_scalar);
    std::free(C_vector);
    return EXIT_SUCCESS;
}

/* Scalar reference routines: keep these unchanged for comparison. */
void q1(const float *A, const float *B, float *C, int N)
{
     for (int i = 0; i < N; i++) {
        C[i] = A[i] * 2.0f + B[i];
    }

 
    
}

void q2(const float *A, const float *B, float *C, int N)
{
    for (int i = 0; i < N; i++) {
        C[i] = A[i] * 3.0f + B[i] * 2.0f;
    }
}

float q3(const float *A, const float *B, int N)
{
    float sum = 0.0f;
    for (int i = 0; i < N; i++) {
        sum = sum + A[i] * B[i];
    }
    return sum;
}

/* TODO Q2A: Replace the scalar loop with SIMD operations and a scalar tail. */
void q1_vec(const float *A, const float *B, float *C, int N)
{
   int i= 0;
    __m256 two = _mm256_set1_ps(2.0f);
     // now processes 8 elements at a time using AVX
     for (;i + 7 <N; i+=8){
        // Load 8 values from array A and b
        __m256 a= _mm256_loadu_ps(&A[i]);
        __m256 b= _mm256_loadu_ps(&B[i]);
        
        // multiply A by 2 add B using FMA
        __m256 result = _mm256_fmadd_ps(a, two, b);
         // store the 8 calculated results in array C
        _mm256_storeu_ps(&C[i], result);
     } // processes the remaining elements individually
     for(; i< N; i++){
        C[i]= A[i]* 2.0f + B[i];
     }
}

/* TODO Q2B: Replace the scalar loop with SIMD operations and a scalar tail. */
void q2_vec(const float *A, const float *B, float *C, int N)
{
    int i=0;

    __m256 three= _mm256_set1_ps(3.0f);
    __m256 two= _mm256_set1_ps(2.0f);

    for(; i + 7< N; i +=8){

        __m256 a= _mm256_loadu_ps(&A[i]);
        __m256 b= _mm256_loadu_ps(&B[i]);

    // multiplying B by 2
    __m256 b_result =_mm256_mul_ps(b, two);
    //now multiplying A by 3 and adding the previous result using FMA
    __m256 result= _mm256_fmadd_ps(a, three, b_result);
    // now storing all the 8 calculated results in array C
    _mm256_storeu_ps(&C[i], result);
    }
   for (; i <N; i++) {
    C[i]= A[i] *3.0f + B[i] *2.0f;
   }
    
}

/* TODO Q2C: Accumulate products in SIMD registers, reduce, then process the tail. */
float q3_vec(const float *A, const float *B, int N)
{
    int i =0;
    // initialising an AVX register with eight zeros
    __m256 sum_vec= _mm256_setzero_ps();

    for (; i + 7 < N: i += 8){
__m256 a= _mm256_loadu_ps(&A[i]);
__m256 b= _mm256_loadu_ps(&B[i]);

//multiplying A and B and accumulate the result
sum_vec= _mm256_fmadd_ps(a, b, sum_vec);
}

__m128 low = _mm256_castps256_ps128(sum_vec);
__m128 high = _mm256_extractf128_ps(sum_vec, 1);

//add the two halves together
__m128 sum128 = _mm_add_ps(low, high);

//combine the remaining values using horizontal addition
sum128 = _mm_hadd_ps(sum128, sum128);
sum128 = _mm_hadd_ps(sum128, sum128);
//convert the final SIMD result into a scalar float
float sum = _mm_cvtss_f32(sum128);
for (; i < N; i++) {
    sum += A[i] * B[i];
}

//return the final calculated sum
return sum;
    
}