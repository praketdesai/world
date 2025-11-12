#ifndef PHYSICALS_H
#define PHYSICALS_H
#include "../genetics/Genome.h"
#include "Encoding.h"

class Physicals {
    private:
    int fast_twich_percentage;
    int slow_twich_percentage;
    int muscle_mass;
    int muscle_density;
    int bone_density;
    int natural_body_fat_percentage;

    int maximum_strength;
    int maximum_height;
    int maximum_speed;
    Genome* genome;

    void initialize_maximums_from_genome() {
        // find all relevant genes, interpret them and set values
    }

    public:
    Physicals(Genome* genome_ptr) : genome(genome_ptr) {
        initialize_maximums_from_genome();
    }
    ~Physicals() {}

    Genome* get_genome() const {
        return genome;
    }
};

#endif // PHYSICALS_H