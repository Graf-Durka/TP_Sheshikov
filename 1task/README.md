# TASK 1

### Build

```bash
cmake -S. -Bbuild -DDATA_TYPE=ON -> float  
cmake -S. -Bbuild -DDATA_TYPE=OFF или не задано -> double   

cmake --build build

./build/sin
```

### Types
  float -> -0.0277862  
  double -> 4.89582e-11  
