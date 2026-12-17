## more iostream

### pair
```cpp
template <typename T1, typename T2>
istream& operator>> (istream& is, pair<T1, T2>& v) {
  return is >> v.first >> v.second;
}

template <typename T1, typename T2>
ostream& operator<< (ostream& os, const pair<T1, T2>& v) {
  return os << format("({}, {})", v.first, v.second);
}
```

### __float128
```cpp
istream& operator>> (istream& is, __float128& v) {
  long double a; is >> a;
  v = a;
  return is;
}
ostream& operator<< (ostream& os, const __float128& v) {
  return cout << (long double)v;
}
```

## cout precision
```cpp
cout << fixed;

cout << setprecision(n);
```