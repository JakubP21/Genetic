#include "GeneticAlgorithm.h"
#include "Point.h"
#include "GroupingEvaluator.h"
#include <iostream>
#include "Individual.h"
#include "GaussianGroupingEvaluatorFactory.h"

using namespace NGroupingChallenge;
int main() {
	const int pop_size = 20;
	const int number_of_groups = 8;
	const int genotype_length = 20;
	const double cross_prob = 0.8;
	const double mut_prob = 0.0;
	const int max_iterations = 1000;


	CGaussianGroupingEvaluatorFactory evaluator_factory(number_of_groups, genotype_length,4);

	evaluator_factory
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0)
		.cAddDimension(-100, 100, 1.0, 1.0);

	CGroupingEvaluator* evaluator = evaluator_factory.pcCreateEvaluator(0);

	GeneticAlgorithm genetic_algorithm(*evaluator, pop_size, cross_prob, mut_prob, max_iterations, evaluator);


	genetic_algorithm.Run();
	Individual individual = genetic_algorithm.GetBestIndividual();
	for (int gene : individual.getGenotype()) {
		std::cout << gene;
	}
	delete evaluator;

	return 0;
}