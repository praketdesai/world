#ifndef PHYSICALS_H
#define PHYSICALS_H
#include "../genetics/Genome.h"

class Physicals {
    private:
    Genome* genome;

    public:
    Physicals(Genome* genome_ptr) : genome(genome_ptr) {}
    ~Physicals() {}

    Genome* get_genome() const {
        return genome;
    }
};

#endif // PHYSICALS_H