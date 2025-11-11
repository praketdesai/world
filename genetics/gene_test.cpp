#include "Genome.h"
#include "Encoding.h"
#include <iostream>
#include <chrono>
#include <ctime>
#include <cstdlib>
using std::cout;
using std::endl;

std::string generate_sequence_string(int length) {
    std::string seq;
    for (int i = 0; i < length; ++i) {
        seq += (rand() % 2) ? '1' : '0';
    }
    return seq;
}

std::bitset<Genome::HAPLOID_SET_SIZE> generate_sequence_bitset(int length) {
    std::bitset<Genome::HAPLOID_SET_SIZE> sequence;
    sequence.reset();
    std::string seq;
    for (int i = 0; i < length; ++i) {
        sequence[i] = (rand() % 2) ? 1 : 0;
    }
    return sequence;
}


int main() {
    // Start timer
    {
        auto start_time = std::chrono::high_resolution_clock::now();
        auto start_time_t = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        cout << "Start time: " << std::ctime(&start_time_t) << std::endl;

        std::string maternal_str = generate_sequence_string(Genome::HAPLOID_SET_SIZE);
        std::string paternal_str = generate_sequence_string(Genome::HAPLOID_SET_SIZE);
        Genome genome(maternal_str, paternal_str);
        cout << "Printing gene 1: " << genome.get_gene(Genome::Haploid::Maternal, 0, 1) << std::endl;
        cout << "Printing gene 2: " << genome.get_gene(Genome::Haploid::Maternal, 0, 2) << std::endl;
        
        // End timer and print results
        auto end_time = std::chrono::high_resolution_clock::now();
        auto end_time_t = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        cout << "End time: " << std::ctime(&end_time_t);
        
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
        cout << "Execution time: " << duration.count() << " microseconds" << std::endl;
    }
    
    {
        auto start_time = std::chrono::high_resolution_clock::now();
        auto start_time_t = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        cout << "Start time: " << std::ctime(&start_time_t);

        std::bitset<Genome::HAPLOID_SET_SIZE> maternal_str = generate_sequence_bitset(Genome::HAPLOID_SET_SIZE);
        std::bitset<Genome::HAPLOID_SET_SIZE> paternal_str = generate_sequence_bitset(Genome::HAPLOID_SET_SIZE);
        Genome genome(maternal_str, paternal_str);

        cout << "Printing gene 1: " << genome.get_gene_bitset(Genome::Haploid::Maternal, 0, 1).to_string() << std::endl;
        cout << "Printing gene 2: " << genome.get_gene_bitset(Genome::Haploid::Maternal, 0, 2).to_string() << std::endl;

        // End timer and print results
        auto end_time = std::chrono::high_resolution_clock::now();
        auto end_time_t = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        cout << "End time: " << std::ctime(&end_time_t);

        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
        cout << "Execution time: " << duration.count() << " microseconds" << std::endl;
    }

    Encoding::print_mapped_chromosome(1);


}
