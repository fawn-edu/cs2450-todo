#include <format>
#include <fstream>
#include <cstdio>
#include <vector>

#include "log.hpp"
#include "task.hpp"
#include "task_controller.hpp"
#include "task_view.hpp"

int main(int argc, char **argv) {
	{
		log::debug() << "Starting " << argv[0] << '\n';
	}
	// Load tasks from todo.txt
	std::vector<task> tasks{};
	{
		log::debug() << "Reading todo.txt\n";
	}
	std::ifstream itodo{"todo.txt", std::ios::app};
	if (!itodo.is_open()) {
		constexpr auto msg = "Could not open todo.txt for reading\n";
		log::error() << msg;
		fputs(msg, stderr);
		return 1;
	}
	{
		log::debug() << "Parsing todo.txt\n";
	}
	auto linenr = 1u;
	for (std::string line; getline(itodo, line); ++linenr) {
		try {
			tasks.emplace_back(task::parse(line));
		} catch (std::invalid_argument &e) {
			const auto msg = std::format("Syntax error in todo.txt on line {}: {}\n", linenr, e.what());
			log::error() << msg;
			log::debug() << line << '\n';
			fputs(msg.c_str(), stderr);
			return 1;
		}
	}

	task_controller c{tasks};
	task_view{c}.run();

	// Save tasks to todo.txt
	{
		log::debug() << "Writing todo.txt\n";
	}
	std::ofstream otodo{"todo.txt", std::ios::trunc};
	if (!otodo.is_open()) {
		constexpr auto msg = "Could not open todo.txt for writing\n";
		log::error() << msg;
		fputs(msg, stderr);
		return 1;
	}
	for (const auto &task : tasks) otodo << std::format("{}\n", task);
	{
		log::debug() << "Terminating " << argv[0] << '\n';
	}
	return 0;
}
