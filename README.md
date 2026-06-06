# Performance Benchmarks

### 1) **Token Transfer**
JParser using std::move instead of normal
| Method | Latency |
| :--- | :--- |
| Standard Copy | ~225.0 ms |
| **std::move** | **~0.000065 ms** |


```c++
JParser parser(std::move(lexer.tokens)); //Called externally

//First
JParser::JParser(std::vector<Token>&& tokens) noexcept{
    this->tokens = tokens;
}
//Second
JParser::JParser(std::vector<Token>&& tokens) noexcept{
    this->tokens = std::move(tokens);
}
```

### C++ Fileread vs C File read
|Implementation|Avg. Latency|Throughput|
| :--- | :--- | :--- |
|C++ `std::ifstream`|~0.058s|1.17 GB/s|Higher overhead due to std::locale and stream buffering.
|C-Style `fread`|~0.044s|1.54 GB/s|Direct syscall wrapper; bypasses complex stream logic.

### Tokenisation Optimisation
|Implementation|Avd. Latency|
| :--- | :--- |
| Normal|~0.90s|
|`tokens.reserve(size/10)`| ~0.75s|
|`tokens.reserve(size/5)`| ~0.55s|
|`tokens.reserve(size/3)`|~0.42s~|
|`tokens.reserve(size)`|~0.45s|

### Parsing Optimisation
|Implementation|Avd. Latency| Advantages|
| :--- | :--- | :-- |
| Normal|~2.3s| Checks globally if point is , or .|
| `#include <charconv>`|~2.0s| No allocation and no global checking|
| Move symatics for *list* and *dict* of JObjects|~0.55s| Lack of move symatics for `std::vector<JObject> list;` and `std::unordered_map<std::string, JObject>`  `string` had RVO|
|Map Emplace back| ~0.5s | Search, default constrcut and copy vs Made for construction|
```c++
//From
case TokenType::Int:{
    return JObject(std::stoi(std::string(advance().lexeme)));
}
case TokenType::Float:{
    return JObject(std::stof(std::string(advance().lexeme)));
}

#include <charconv>
//-march=native: Allows from_chars to use specific CPU instructions (like AVX) for math.
//-flto: Link Time Optimization—helps inline the parsing logic across different .cpp files.
case TokenType::Int:{
    int value=0;
    auto lex = advance().lexeme;
    std::from_chars(lex.data(), lex.data() + lex.size(), value);
    return JObject(value);
}
case TokenType::Float:{
    float value;
    std::string_view lex = advance().lexeme;
    auto [ptr, ec] = std::from_chars(lex.data(), lex.data() + lex.size(), value);
    
    if (ec == std::errc()) return JObject(value);
    return JObject(0.0f);
}



// for 4
dict[key] = parse_value();
to
dict.emplace(std::move(key),parse_value()); 
```
