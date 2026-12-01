#include <format>
#include <fstream>
#include <cstdio>
#include <vector>

#include "log.hpp"
#include "task.hpp"
#include "task_controller.hpp"
#include "task_view.hpp"

int main(int argc, char **argv) {
	log::debug("Starting {}", argv[0]);
	// Load tasks from todo.txt
	std::vector<task> tasks{};
	log::debug("Loading tasks from todo.txt");
	std::ifstream itodo{"todo.txt", std::ios::app};
	if (!itodo.is_open()) {
		log::error("Could not open todo.txt for reading");
		return 1;
	}
	auto linenr = 1u;
	for (std::string line; getline(itodo, line); ++linenr) {
		try {
			tasks.emplace_back(task::parse(line));
		} catch (std::invalid_argument &e) {
			log::error("Syntax error in todo.txt on line {}: {}", linenr, e.what());
			log::debug("{}", line);
			return 1;
		}
	}

	log::debug("Creating controller");
	task_controller c{tasks};
	log::debug("Creating view");
	task_view{c}.run();

	// Save tasks to todo.txt
	log::debug("Saving tasks to todo.txt");
	std::ofstream otodo{"todo.txt", std::ios::trunc};
	if (!otodo.is_open()) {
		log::error("Could not open todo.txt for writing");
		return 1;
	}
	for (const auto &task : tasks) otodo << std::format("{}\n", task);
	log::debug("Terminating {}", argv[0]);
	return 0;
}
