int main()
{
    int a { 5 }; // 1a compiles fine 
    int b { 'a' }; // 1b numeric promotion from char to int
    int c { 5.4 }; // 1c narrowing conversion (compile error)
    int d { true }; // 1d numeric promotion
    int e { static_cast<int>(5.4) }; // 1e narrowing conversion, compiles

    double f { 5.0f }; // 1f muneric promotion
    double g { 5 }; // 1g  numeric conversion

    // Extra credit section
    long h { 5 }; // 1h numetic conversion from int to long 

    float i { f }; // 1i (uses previously defined variable f) wont compile, narrowing conversion 
    float j { 5.0 }; // 1j compiles fine numeric conversion

}