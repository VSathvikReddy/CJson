#include "lexer.h"

#include <fstream>
#include <iostream>
#include <cstring>
#include <unordered_map>
#include <chrono>

bool is_digit(char c){
    return c>='0' && c<='9';
}
bool is_alpha(char c){
    return (c>='a' && c<='z') || (c>='A' && c<='Z');
}

Lexer::Lexer(const char* file_path){
    auto start = std::chrono::high_resolution_clock::now();

    FILE* f = fopen(file_path, "rb");
    if (!f) return;

    // Seek to end to get size
    fseek(f, 0, SEEK_END);
    size_t size = ftell(f);
    fseek(f, 0, SEEK_SET);

    this->file_data = new char[size];
    size_t bytesRead = fread(this->file_data, 1, size, f);
    fclose(f);

    this->m_Source = std::string_view(this->file_data, bytesRead);


    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "File reading time: " << elapsed.count() << " seconds" << std::endl;

    start = std::chrono::high_resolution_clock::now();
    this->tokens.reserve(size/3);
    tokenize();
    end = std::chrono::high_resolution_clock::now();
    elapsed = end - start;
    std::cout << "Tokenization time: " << elapsed.count() << " seconds" << std::endl;
}
Lexer::~Lexer(){
    if(file_data){
        delete[] file_data;
        file_data = nullptr;
    }
}

void Lexer::debug_print(){
    for(const auto& token:tokens){
        std::cout<<"Token: "<<static_cast<char>(token.type)<<" Lexeme: "<<token.lexeme<<"\n";
    }
}

//Looks at current char without consuming it
char Lexer::peek(){
    if (eof()) return '\0';
    return m_Source[m_Pos];
}
//Consumes and returns the current char
char Lexer::advance(){
    if (eof()) return '\0';
    return m_Source[m_Pos++];
}
bool Lexer::eof(){
    return m_Pos>=m_Source.size();
}

void Lexer::skip_whitespace(){
    while (!eof()){
        char c = peek();
        switch (c) {
            case ' ':
            case '\r':
            case '\t':
                advance();
                break;
            case '\n':
                advance();
                break;
            default:
                return;
        }
    }
}

//Assume the current char is '"'
void Lexer::read_string(){
    if(peek()!='"'){
        std::cerr<<"String read error"<<std::endl;
        exit(1);
    }advance();

    int start = m_Pos;

    while(peek()!='"' && !eof()){
        advance();
    }
    std::string_view lexme = m_Source.substr(start,m_Pos-start);
    if(eof()){
        std::cerr<<"Incomplete string: "<<lexme<<std::endl;
    }advance();

    tokens.emplace_back(TokenType::String,lexme);
}
//Assume the current char is a digit or '-'
//Only - and only . are allowed be careful
void Lexer::read_number(){
    if(!is_digit(peek()) && peek()!='-'){
        std::cerr<<"Number read error"<<std::endl;
        exit(1);
    }

    int start = m_Pos;
    bool has_dot = false;

    if(peek()=='-') advance(); //Negative number

    while(is_digit(peek()) || peek()=='.'){
        if(peek()=='.'){
            if(has_dot){
                std::cerr<<"Invalid number format: "<<m_Source.substr(start,m_Pos-start)<<std::endl;
                exit(1);
            }
            has_dot = true;
        }
        advance();
    }

    std::string_view lexme = m_Source.substr(start,m_Pos-start);
    if(has_dot){
        tokens.emplace_back(TokenType::Float,lexme);
    }else{
        tokens.emplace_back(TokenType::Int,lexme);
    }
}

void Lexer::read_identifier(){
    int start = m_Pos;
    while (is_alpha(peek()) || peek()=='_'){
        advance();
    }
    std::string_view lexeme = m_Source.substr(start,m_Pos-start);

    if (lexeme == "true") tokens.emplace_back(TokenType::Bool, lexeme);
    else if (lexeme == "false") tokens.emplace_back(TokenType::Bool, lexeme);
    else{
        std::cerr<<"Unknown identifier: "<<lexeme<<std::endl;
    }
}
//Identifiers not implemented yet true, false and null left
void Lexer::tokenize() {
    while (!eof()){
        skip_whitespace();
        if (eof()) break;

        // Try single characters first
        char c = peek();
        switch (c) {
            case '{': tokens.emplace_back(TokenType::LBrace, m_Source.substr(m_Pos++, 1)); break;
            case '}': tokens.emplace_back(TokenType::RBrace, m_Source.substr(m_Pos++, 1)); break;
            case '[': tokens.emplace_back(TokenType::LBracket, m_Source.substr(m_Pos++, 1)); break;
            case ']': tokens.emplace_back(TokenType::RBracket, m_Source.substr(m_Pos++, 1)); break;
            case ',': tokens.emplace_back(TokenType::Comma, m_Source.substr(m_Pos++, 1)); break;
            case ':': tokens.emplace_back(TokenType::Colon, m_Source.substr(m_Pos++, 1)); break;
            case '"': read_string();break;
            case '-': // Fallthrough to number
            case '0': case '1': case '2': case '3': case '4':
            case '5': case '6': case '7': case '8': case '9':
                read_number();
                break;
            default:
                read_identifier();
                break;
        }
    }
}

