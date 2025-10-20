//Компілятор: Microsoft Visual C++ 2022 (MSVC)
//variant 13
//Tsalikov Andriy
#include <iostream>
#include <vector>
#include <numeric>
#include <chrono>
#include <format>
#include <random>
#include <execution>
#include <syncstream>
#include <thread>

using namespace std;

int main() {
    system("chcp 65001");

   
    cout << endl;

    mt19937 gen(random_device{}());
    uniform_int_distribution<int> dist(1, 100);

    
    vector<int> sizes = {1000000, 2000000, 3000000, 4000000};

    for (int size : sizes) {
        cout << "Послідовність з " << size << " випадкових елементів" << endl;
        cout << endl;

        vector<int> sequence;
       

        for (int i = 0; i < size; i++) {
            sequence.push_back(dist(gen)); 
        }
       

       
        cout << "1.Використання reduce без політик ";
        auto start_time = chrono::system_clock::now();

        long long sum = reduce(sequence.begin(), sequence.end(), 0LL);

        auto duration1 = chrono::system_clock::now() - start_time;

        cout << endl;
        cout << "Результат: " << sum << "\n";
        cout << format("Час виконання: {:%S} секунд\n", duration1);
        cout << endl;



        cout << "2. Тестування різних політик:" << endl;

        cout << "2.1. execution::seq \n";
        auto start_time2_1 = chrono::system_clock::now();
        long long sum2_1 = reduce(execution::seq, sequence.begin(), sequence.end(), 0LL);
        auto duration2_1 = chrono::system_clock::now() - start_time2_1;
        cout << "Результат: " << sum2_1 << "\n";
        cout << format("Час виконання: {:%S} секунд\n", duration2_1);
        cout << endl;



        cout << "2.2. execution::par \n";
        auto start_time2_2 = chrono::system_clock::now();
        long long sum2_2 = reduce(execution::par, sequence.begin(), sequence.end(), 0LL);
        auto duration2_2 = chrono::system_clock::now() - start_time2_2;
        cout << "Результат: " << sum2_2 << "\n";
        cout << format("Час виконання: {:%S} секунд\n", duration2_2);
        cout << endl;

        cout << "2.3. execution::unseq \n";
        auto start_time2_3 = chrono::system_clock::now();
        long long sum2_3 = reduce(execution::unseq, sequence.begin(), sequence.end(), 0LL);
        auto duration2_3 = chrono::system_clock::now() - start_time2_3;
        cout << "Результат: " << sum2_3 << "\n";
        cout << format("Час виконання: {:%S} секунд\n", duration2_3);
        cout << endl;


        cout << "2.4. execution::par_unseq \n";
        auto start_time2_4 = chrono::system_clock::now();
        long long sum2_4 = reduce(execution::par_unseq, sequence.begin(), sequence.end(), 0LL);
        auto duration2_4 = chrono::system_clock::now() - start_time2_4;
        cout << "Результат: " << sum2_4 << "\n";
        cout << format("Час виконання: {:%S} секунд\n", duration2_4);
        cout << endl;


        cout << "3. Власний паралельний алгоритм з різною кількістю потоків:" << endl;
        vector<int> K_values = { 1, 2, 4, 6, 8, 12, 16, 20 };
        int best_K = 1;

        chrono::duration<double> best_time = chrono::duration<double>::max();

        cout << "K    Час     Результат" << endl;
        for (int K : K_values) {
            auto start3 = chrono::system_clock::now();

           
            auto custom_parallel_reduce = [&sequence, K]()  {
                int data_size = sequence.size();

                int chunk_size = data_size / K;

                vector<jthread> threads;
                vector<long long> partial_sums(K, 0);

                
                for (int i = 0; i < K; i++) {
                    int start = i * chunk_size;
                    int end = (i + 1) * chunk_size;

                    
                    if (i == K - 1) {
                        end = data_size;
                    }

                    threads.push_back(jthread([&sequence, &partial_sums, i, start, end]() {
                      
                        partial_sums[i] = reduce(sequence.begin() + start, sequence.begin() + end, 0LL);
                        }));
                }

                
                for (auto& t : threads) {
                    t.join();
                }

               
                return reduce(partial_sums.begin(), partial_sums.end(), 0LL);
                };

            long long custom_sum = custom_parallel_reduce();
            auto duration_custom = chrono::system_clock::now() - start3;
            
            cout << format("{}  {:%S}   {}\n", K, duration_custom, custom_sum);

            if (duration_custom < best_time) {
                best_time = duration_custom;
                best_K = K;
            }
        }

        cout << endl;
        cout << "Найкраще K: " << best_K << endl;
        

        double last = (double)best_K / jthread::hardware_concurrency();
        cout << "Співвідношення K/ядра: " << last;
        
        cout << endl;


    }

  

    return 0;
}