#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "Genome.h"

enum InterpretationStyle {
    Codominance,
    IncompleteDominance
};

class Interpreter {
    public:
    static int basic_sum(std::bitset<Genome::GENE_SIZE> &alleleone) {
        return alleleone[1] + alleleone[2] + alleleone[3];
    }

    static int interpret_genome_basic(std::bitset<Genome::GENE_SIZE> allele_one, std::bitset<Genome::GENE_SIZE> allele_two) {
        // least significant bit will determine dominance
        bool allele_one_dominance = allele_one[0];
        bool allele_two_dominance = allele_two[0];
        if (allele_one_dominance && allele_two_dominance) {
            // assume incomplete dominance, average the two
            return (basic_sum(allele_one) + basic_sum(allele_two)) / 2;
        } else if (allele_one_dominance && !allele_two_dominance) {
            // dominant trait expressed from allele one
            return basic_sum(allele_one);
        } else if (!allele_one_dominance && allele_two_dominance) {
            // dominant trait expressed from allele two
            return basic_sum(allele_two);
        } else {
            // incomplete recessiveness lol, average the two
            return (basic_sum(allele_one) + basic_sum(allele_two)) / 2;
        }
    }
};

#endif // INTERPRETER_H