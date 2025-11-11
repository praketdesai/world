#ifndef GENOME_H
#define GENOME_H
#include <bitset>
#include <stdexcept>
#include <iostream>
class Genome {
    public:
    static constexpr int GENE_SIZE = 4; // bits
    static constexpr int GENES_PER_CHROMOSOME = 16;
    static constexpr int CHROMOSOMES_PER_HAPLOID_SET = 23;
    static constexpr int HAPLOID_SET_SIZE = GENE_SIZE * GENES_PER_CHROMOSOME * CHROMOSOMES_PER_HAPLOID_SET; // 1472 bits
    // Haploid selector: use Haploid::Maternal or ::Paternal
    enum class Haploid : int { Maternal = 0, Paternal = 1 };

    private:
    std::bitset< HAPLOID_SET_SIZE > maternal_sequence;
    std::bitset< HAPLOID_SET_SIZE > paternal_sequence;

    template<size_t ResultSize>
    std::bitset<ResultSize> bitset_subset(const std::bitset<HAPLOID_SET_SIZE>& bs, int start, int length) const {
        std::bitset<ResultSize> result;
        result.reset();
        for (int i = 0; i < length && i < static_cast<int>(ResultSize) && (start + i) < HAPLOID_SET_SIZE; ++i) {
            result[i] = bs[start + i];
        }
        return result;
    }

    public:

    Genome(std::bitset< HAPLOID_SET_SIZE > maternal_seq, std::bitset< HAPLOID_SET_SIZE > paternal_seq) 
        : maternal_sequence(maternal_seq), paternal_sequence(paternal_seq) {
        std::cout << "Called bitset constructor" << std::endl;
    }

    // construct from strings of '0'/'1' representing the full haploid sequences
    Genome(const std::string& maternal_seq_str, const std::string& paternal_seq_str)
        : maternal_sequence(std::bitset<HAPLOID_SET_SIZE>(maternal_seq_str)), 
          paternal_sequence(std::bitset<HAPLOID_SET_SIZE>(paternal_seq_str)) {
        if (static_cast<int>(maternal_seq_str.size()) != HAPLOID_SET_SIZE ||
            static_cast<int>(paternal_seq_str.size()) != HAPLOID_SET_SIZE) {
            throw std::invalid_argument("Haploid sequence strings must be length HAPLOID_SET_SIZE");
        }
        std::cout << "Called string constructor" << std::endl;
    }

    ~Genome() {}

    // Copy constructor
    Genome(const Genome& other) 
        : maternal_sequence(other.maternal_sequence), paternal_sequence(other.paternal_sequence) {
    }

    // Copy assignment operator
    Genome& operator=(const Genome& other) {
        if (this != &other) {
            maternal_sequence = other.maternal_sequence;
            paternal_sequence = other.paternal_sequence;
        }
        return *this;
    }

    // Get a specific gene from either maternal or paternal haploid set
    std::string get_gene(Haploid haploid, int chromosome_index, int gene_index) const {
        int start_index = (chromosome_index * GENES_PER_CHROMOSOME + gene_index) * GENE_SIZE;

        if (haploid == Haploid::Maternal) {
            return maternal_sequence.to_string().substr(start_index, GENE_SIZE);
        } else {
            return paternal_sequence.to_string().substr(start_index, GENE_SIZE);
        }
    }

    std::bitset<GENE_SIZE> get_gene_bitset(Haploid haploid, int chromosome_index, int gene_index) const {
        int start_index = (chromosome_index * GENES_PER_CHROMOSOME + gene_index) * GENE_SIZE;

        if (haploid == Haploid::Maternal) {
            return bitset_subset<GENE_SIZE>(maternal_sequence, start_index, GENE_SIZE);
        } else {
            return bitset_subset<GENE_SIZE>(paternal_sequence, start_index, GENE_SIZE);
        }
    }

    // Get a specific chromosome sequence from either maternal or paternal haploid set
    std::string get_chromosome(Haploid haploid, int chromosome_index) const {
        int start = chromosome_index * GENES_PER_CHROMOSOME * GENE_SIZE;
        if (haploid == Haploid::Maternal) {
            return maternal_sequence.to_string().substr(start, GENES_PER_CHROMOSOME * GENE_SIZE);
        } else {
            return paternal_sequence.to_string().substr(start, GENES_PER_CHROMOSOME * GENE_SIZE);
        }
    }

    std::bitset<GENES_PER_CHROMOSOME * GENE_SIZE> get_chromosome_bitset(Haploid haploid, int chromosome_index) const {
        int start = chromosome_index * GENES_PER_CHROMOSOME * GENE_SIZE;
        if (haploid == Haploid::Maternal) {
            return bitset_subset<GENES_PER_CHROMOSOME * GENE_SIZE>(maternal_sequence, start, GENES_PER_CHROMOSOME * GENE_SIZE);
        } else {
            return bitset_subset<GENES_PER_CHROMOSOME * GENE_SIZE>(paternal_sequence, start, GENES_PER_CHROMOSOME * GENE_SIZE);
        }
    }


    std::string get_full_sequence(Haploid haploid) const {
        if (haploid == Haploid::Maternal) {
            return maternal_sequence.to_string();
        } else {
            return paternal_sequence.to_string();
        }
    }

    std::bitset<HAPLOID_SET_SIZE> get_full_sequence_bitset(Haploid haploid) const {
        if (haploid == Haploid::Maternal) {
            return maternal_sequence;
        } else {
            return paternal_sequence;
        }
    }

    // SETTING
    // haploid: use Haploid::Maternal or ::Paternal
    void update_gene_sequence(Haploid haploid, int chromosome_index, int gene_index, const std::string& new_sequence) {
        int start = (chromosome_index * GENES_PER_CHROMOSOME + gene_index) * GENE_SIZE;
        std::bitset<HAPLOID_SET_SIZE>* sequence;
        if (haploid == Haploid::Maternal) {
            sequence = &maternal_sequence;
        } else {
            sequence = &paternal_sequence;
        }
        for (int i = 0; i < GENE_SIZE; ++i) {
            (*sequence)[start + i] = (new_sequence[i] == '1') ? 1 : 0;
        }
    }

    void update_chromosome_sequence(Haploid haploid, int chromosome_index, const std::string& new_sequence) {
        int gene_count = GENES_PER_CHROMOSOME;
        int gene_size = GENE_SIZE;

        for (int g = 0; g < gene_count; ++g) {
            std::string gene_seq = new_sequence.substr(g * gene_size, gene_size);
            update_gene_sequence(haploid, chromosome_index, g, gene_seq);
        }
    }

    void update_full_sequence(Haploid haploid, const std::string& new_sequence) {
        for (int c = 0; c < CHROMOSOMES_PER_HAPLOID_SET; ++c) {
            std::string chrom_seq = new_sequence.substr(c * GENES_PER_CHROMOSOME * GENE_SIZE,
                                                       GENES_PER_CHROMOSOME * GENE_SIZE);
            update_chromosome_sequence(haploid, c, chrom_seq);
        }
    }

    // REPRODUCTION
    std::bitset<HAPLOID_SET_SIZE> create_payload() const {
        // mix for all 23 chromosomes
        std::bitset<HAPLOID_SET_SIZE> payload;

        int gene_size = GENE_SIZE;
        int total_genes = HAPLOID_SET_SIZE / gene_size;

        for (int i = 0; i < total_genes; ++i) {
            // randomly choose from maternal or paternal
            bool from_maternal = (rand() % 2) == 0;
            for (int b = 0; b < gene_size; ++b) {
                int bit_index = i * gene_size + b;
                if (from_maternal) {
                    // set bit from maternal
                    payload.set(bit_index, maternal_sequence[bit_index]);
                } else {
                    // set bit from paternal
                    payload.set(bit_index, paternal_sequence[bit_index]);
                }
            }
        }
        return payload;
    }

};

#endif