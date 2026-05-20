#include "Individual.h"

namespace NGroupingChallenge {
    Individual::Individual(int genotype_size, int lower_bound, int upper_bound, std::mt19937& random_engine)
        : genotype(genotype_size), fitness(-1)
        {
        std::uniform_int_distribution<int> dist(lower_bound, upper_bound);
        for (int& gene : genotype) {
            gene = dist(random_engine);
        }
    }

    double Individual::getFitness(const CGroupingEvaluator& evaluator) const {
        return evaluator.dEvaluate(genotype);
    }

    void Individual::mutate(double mutation_prob,int group_num, std::mt19937& random_engine) {
        std::uniform_real_distribution<double> prob_dist(0.0, 1.0);
        std::uniform_int_distribution<int> value_dist(1,group_num);

        for (int& gene : genotype) {
            if (prob_dist(random_engine) < mutation_prob) {
                gene = value_dist(random_engine);
            }
        }
    }

    std::pair<Individual, Individual> Individual::crossover(const Individual& other, std::mt19937& random_engine) const {
        std::uniform_int_distribution<int> dist(1, static_cast<int>(genotype.size() - 1));
        int crossover_point = dist(random_engine);
        Individual child1 = *this;
        Individual child2 = other;

        for (size_t i = crossover_point; i < genotype.size(); ++i) {
            std::swap(child1.genotype[i], child2.genotype[i]);
        }

        return {child1, child2};
    }
}
