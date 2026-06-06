#include "parser.h"
#include "jobject.h"
#include "lexer.h"

#include <chrono>
#include <iostream>
#include <charconv>

JParser::JParser(std::vector<Token>& tokens) noexcept{
    auto start = std::chrono::high_resolution_clock::now();
    this->tokens = std::move(tokens);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Token moving time: " << elapsed.count() << " seconds" << std::endl;
}
JObject JParser::result(){
    auto start = std::chrono::high_resolution_clock::now();

    auto result = parse_value();
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Parsing time: " << elapsed.count() << " seconds" << std::endl;

    return result;
}

JObject JParser::parse_value(){
    Token t = peek();

    switch(t.type){
        case TokenType::Bool:{
            return JObject(advance().lexeme == "true");
        }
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
        case TokenType::String: {
            return JObject(std::string(advance().lexeme));
        }
        case TokenType::LBracket: {
            return parse_list();
        }
        case TokenType::LBrace:{
            return parse_dict();
        }
        default:
            std::cerr << "Unexpected token!" << std::endl;
            exit(1);
    }
}

JObject JParser::parse_list(){
    advance();
    std::vector<JObject> list;

    while (peek().type != TokenType::RBracket) {
        list.push_back(parse_value());

        if (peek().type == TokenType::Comma){
            advance(); // Consume ','
        }
    }
    advance(); // Consume ']'
    return JObject(std::move(list));
}

JObject JParser::parse_dict(){
    advance(); // Consume '{'
    std::unordered_map<std::string, JObject> dict;

    while (peek().type != TokenType::RBrace) {
        std::string key = std::string(advance().lexeme); // Key must be string
        if(advance().type != TokenType::Colon){
            std::cerr << "Expected ':' after "<<key << std::endl;
            exit(1);
        } // Consume ':'
        
        dict.emplace(std::move(key),parse_value()); // RECURSION HAPPENS HERE

        if (peek().type == TokenType::Comma) {
            advance(); // Consume ','
        }
    }
    advance(); // Consume '}'
    return JObject(std::move(dict));
}


const Token& JParser::peek(){
    return tokens[m_Pos];
}
const Token& JParser::advance(){
    return tokens[m_Pos++];
}