#ifndef CGENETICALGORITHM_H
#define CGENETICALGORITHM_H

#include "GroupingEvaluator.h"
#include "Individual.h"
#include <vector>
#include <random>

namespace NGroupingChallenge {

	class GeneticAlgorithm {
	public:
		GeneticAlgorithm(CGroupingEvaluator& evaluator, int popSize, double crossProb, double mutProb, int maxIterations, CGroupingEvaluator* pc_evaluator);

		void Initialize();
		void Run();
		void PrintPopulation() const;

		const Individual& GetBestIndividual() const;
	private:
		void EvaluatePopulation();
		void PerformCrossover();
		void PerformMutation();
		const int SelectParent(int index);
		const int SelectParentRandom();

		CGroupingEvaluator& evaluator;
		int pop_size;
		double cross_prob;
		double mut_prob;
		int max_iterations;
		std::vector<Individual> population;
		Individual best_individual;
		Individual current_best_individual;
		double current_best_fitness;
		double best_fitness = std::numeric_limits<double>::max();

		std::mt19937 random_engine;
	};

} // namespace NGroupingChallenge

#endif // CGENETICALGORITHM_H
