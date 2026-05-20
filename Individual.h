#ifndef CINDIVIDUAL_H
#define CINDIVIDUAL_H

#include "GroupingEvaluator.h"
#include <vector>
#include <random>
#include <utility>

namespace NGroupingChallenge {

    class Individual {
    public:
        Individual(int genotype_size, int lower_bound, int upper_bound, std::mt19937& random_engine);
        Individual() = default;
        double getFitness(const CGroupingEvaluator& evaluator) const;
        void mutate(double mutation_prob,int group_num, std::mt19937& random_engine);
        std::pair<Individual, Individual> crossover(const Individual& other, std::mt19937& random_engine) const;
        const std::vector<int>& getGenotype() const { return genotype; }

    private:
        std::vector<int> genotype;
        mutable double fitness = -1;
        int group_number;
    };

} // namespace NGroupingChallenge

#endif // CINDIVIDUAL_H
