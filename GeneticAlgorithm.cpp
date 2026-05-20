#include "GeneticAlgorithm.h"
#include <iostream>
#include <limits>
#include <utility>

namespace NGroupingChallenge {

GeneticAlgorithm::GeneticAlgorithm(CGroupingEvaluator& evaluator, int popSize, double crossProb, double mutProb, int maxIterations, CGroupingEvaluator* pc_evaluator)
    : evaluator(evaluator),
      pop_size(popSize),
      cross_prob(crossProb),
      mut_prob(mutProb),
      max_iterations(maxIterations),
      random_engine(std::random_device{}()) {}


void GeneticAlgorithm::Initialize() {
    population.clear();

    for (int i = 0; i < pop_size; i++) {
        population.emplace_back(
            evaluator.iGetNumberOfPoints(),
            evaluator.iGetLowerBound(),
            evaluator.iGetUpperBound(),
            random_engine
        );
    }
}

void GeneticAlgorithm::Run() {
    Initialize();

    for (int iteration = 0; iteration < max_iterations; iteration++) {
        //vPrintPopulation();
        EvaluatePopulation();
        PerformCrossover();
        PerformMutation();
        //std::cout<< "Iteration " << iteration  << " Best Fitness: " << d_current_best_fitness << std::endl << std::endl;
    }
    /*for (int gene : c_best_individual.getGenotype()) {
        std::cout << gene;
    }*/
    std::cout<<"Best fitness: " << best_fitness << std::endl;
}

const Individual& GeneticAlgorithm::GetBestIndividual() const {
    return best_individual;
}

void GeneticAlgorithm::EvaluatePopulation() {
    current_best_fitness = std::numeric_limits<double>::max();

    for (Individual& individual : population) {
        double fitness = individual.getFitness(evaluator);

        if (fitness < current_best_fitness) {
            current_best_fitness = fitness;
            current_best_individual = individual;
        }
        if (current_best_fitness < best_fitness) {
            best_fitness = current_best_fitness;
            best_individual = current_best_individual;
        }
    }
}

void GeneticAlgorithm::PerformCrossover() {
    std::vector<Individual> new_population;
    std::uniform_real_distribution<double> cross_distribution(0.0, 1.0);

    while (new_population.size() < population.size()) {
        const Individual& parent1 = population[SelectParentRandom()];
        const Individual& parent2 = population[SelectParentRandom()];

        if (cross_distribution(random_engine) < cross_prob) {
            auto [child1, child2] = parent1.crossover(parent2, random_engine);
            new_population.push_back(child1);
            if(population.size() < pop_size) {
                new_population.push_back(child2);
            }

        } else {
            new_population.push_back(parent1);
            if(population.size() < pop_size) {
                new_population.push_back(parent2);
            }
        }
    }

    population = std::move(new_population);
}

void GeneticAlgorithm::PerformMutation() {
    for (Individual& individual : population) {
        individual.mutate(mut_prob,evaluator.iGetUpperBound(), random_engine);
    }
}
const int GeneticAlgorithm::SelectParent(int index) {
    if (population.empty()) {
        throw std::runtime_error("Population is empty. Cannot select a parent.");
    }

    size_t fittestIndex = 0;
    double bestFitness = population[0].getFitness(evaluator);
    for (size_t i = 1; i < population.size(); ++i) {
        double fitness = population[i].getFitness(evaluator);
        if (fitness < bestFitness && i != index) {
            bestFitness = fitness;
            fittestIndex = i;
        }
    }

    return fittestIndex;
}
const int GeneticAlgorithm::SelectParentRandom() {
    uniform_int_distribution<int> c_distribution(0, population.size() - 1);
    int i_random_index1 = c_distribution(random_engine);
    int i_random_index2 = c_distribution(random_engine);
    const Individual &cParent1 = population[i_random_index1];
    const Individual &cParent2 = population[i_random_index2];
    if (cParent1.getFitness(evaluator) < cParent2.getFitness(evaluator)) {
        return i_random_index1;
    } else {
        return i_random_index2;
    }
}

void GeneticAlgorithm::PrintPopulation() const {
for (size_t i = 0; i < population.size(); ++i) {
    const Individual& individual = population[i];
    std::cout << "Individual " << i + 1 << ": ";
    for (int gene : individual.getGenotype()) {
        std::cout << gene;
    }
    std::cout << " (Fitness: " << individual.getFitness(evaluator) << ")\n";
    }
    std::cout<<std::endl;
}

} // namespace NGroupingChallenge
