
# Setup
Install Conan dependencies requiring a C++23 target:

```
conan install . --build=missing --settings=build_type=Debug --settings=compiler.cppstd=20
conan install . --build=missing --settings=build_type=Release --settings=compiler.cppstd=20
conan install . --build=missing --settings=build_type=RelWithDebInfo --settings=compiler.cppstd=20
```
