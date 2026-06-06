#include "json.h"

#include <chrono>
#include <iostream>

using namespace std;
int main(){
    // auto start1 = std::chrono::high_resolution_clock::now();
    // JObject json1("test.json");
    // //cout<<json1<<endl;
    // auto end1 = std::chrono::high_resolution_clock::now();
    // std::chrono::duration<double> elapsed1 = end1 - start1;
    // std::cout << "Nomral Parsing time: " << elapsed1.count() << " seconds\n" << std::endl;

    // auto start = std::chrono::high_resolution_clock::now();
    // JObject json("big_test.json");
    // auto end = std::chrono::high_resolution_clock::now();
    // std::chrono::duration<double> elapsed = end - start;
    // std::cout << "68MB Overall time: " << elapsed.count() << " seconds" << std::endl;
    JObject json("test.json");
    std::cout<<json["entities"][0]["attributes"]["xp"]<<std::endl;

    // std::cout<<sizeof(JObject)<<std::endl;
}