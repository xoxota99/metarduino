#ifndef UNITY_CONFIG_H
#define UNITY_CONFIG_H

// Unity configuration for Metarduino project

// Allow floating point comparisons
#define UNITY_INCLUDE_FLOAT
#define UNITY_FLOAT_PRECISION 0.00001f

// Allow double precision comparisons
#define UNITY_INCLUDE_DOUBLE
#define UNITY_DOUBLE_PRECISION 1e-12

// Maximum number of test cases in a test suite
#define UNITY_MAX_TESTS 50

// Maximum length of test name
#define UNITY_MAX_TEST_NAME_LENGTH 128

// Maximum length of test failure message
#define UNITY_MAX_TEST_FAILURE_MESSAGE_LENGTH 256

// Note: Output is handled via putchar defined in unity_putchar.c

#endif // UNITY_CONFIG_H
