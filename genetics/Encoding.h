#ifndef ENCODING_H
#define ENCODING_H
#include "Genome.h"
#include <vector>
#include <map>


class Encoding {

private:
    static std::map<std::string, std::pair<int, int>> gene_map; // maps gene name to (chromosome_index, gene_index)
    static std::map<std::pair<int, int>, std::string> index_map; // maps gene name to (chromosome_index, gene_index)


public:
// stores a dictionary that maps a string gene name to a chromosome and gene index

    static void init();

    static void add_gene_mapping(const std::string& gene_name, int chromosome_index, int gene_index) {
        gene_map[gene_name] = std::make_pair(chromosome_index, gene_index);
        index_map[std::make_pair(chromosome_index, gene_index)] = gene_name;
    }

    static std::pair<int, int> get_gene_indices(const std::string& gene_name) {
        if (gene_map.find(gene_name) != gene_map.end()) {
            return gene_map[gene_name];
        } else {
            throw std::invalid_argument("Gene name not found in mapping.");
        }
    };

    static std::vector<std::pair<int, int>> get_all_relevant_genes(const std::string& gene_class) {
        std::vector<std::pair<int, int>> relevant_genes = {};
        for (const auto& [gene_name, indices] : gene_map) {
            if (gene_name.find(gene_class) != std::string::npos) {
                relevant_genes.push_back(indices);
            }
        }
    };

    static std::string get_gene_name(int chromosome_index, int gene_index) {
        auto key = std::make_pair(chromosome_index, gene_index);
        if (index_map.find(key) != index_map.end()) {
            return index_map[key];
        } else {
            throw std::invalid_argument("Gene indices not found in mapping.");
        }
    }

    static void print_mapped_chromosome(int chromosome_index) {
        for (int i = 0; i < Genome::GENES_PER_CHROMOSOME; ++i) {
            if (index_map.find(std::make_pair(chromosome_index, i)) != index_map.end()) {
                std::cout << "chromosome: " << chromosome_index << " gene: " << i << ": " << index_map[std::make_pair(chromosome_index, i)] << std::endl;
            } else {
                std::cout << "chromosome: " << chromosome_index << " gene: " << i << ": [No mapping]" << std::endl;
            }
        }
    }

    static void print_mapped_genome() {
        for (int c = 0; c < Genome::CHROMOSOMES_PER_HAPLOID_SET; ++c) {
            print_mapped_chromosome(c);
        }
    }

};
#endif // ENCODING_H
