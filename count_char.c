int count_char(const char *s, int n, char c) {
    int k = 0;
    for (int i = 0; i < n; i++)
        if (s[i] == c) k++;
    return k;
}
