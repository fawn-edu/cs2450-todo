#pragma once

#include <chrono>
#include <cstddef>
#include <optional>
#include <string>
#include <utility>

#include "log.hpp"
#include "task_controller.hpp"

// Command interface: task actions are executed through one entry point.
struct TaskCommand {
	virtual ~TaskCommand() = default;
	virtual void execute(task_controller& controller) = 0;
};

struct TaskInput {
	std::string name;
	std::optional<char> priority;
	std::optional<std::chrono::sys_seconds> due;
};

template<>
struct std::formatter<TaskInput> {
	static constexpr auto parse(std::format_parse_context& ctx) {
		return ctx.begin();
	}

	/// @brief Formats a @ref TaskInput
	static auto format(const TaskInput& t, std::format_context& ctx)  {
		const auto priority = t.priority
			? std::format("({}) ", *t.priority)
			: "";
		const auto due_date = t.due
			? std::format("due:{:%FT%TZ} ", *t.due)
			: "";
		return std::format_to(ctx.out(), "{}{}{}",
			priority,
			due_date,
			t.name
		);
	}
};

// No index means create; an existing index means edit.
class SaveTaskCommand final : public TaskCommand {
public:
	SaveTaskCommand(TaskInput input, std::optional<std::size_t> index = std::nullopt)
		: input_(std::move(input)), index_(index) {}

	void execute(task_controller& controller) override {
		if (index_) {
			log::info("Edited task {}: {}", *index_, input_);
			controller.edit_task(*index_, input_.name, input_.priority, input_.due);
		} else {
			log::info("Created task: {}", input_);
			controller.add_task(input_.name, input_.priority, input_.due);
		}
	}

private:
	TaskInput input_;
	std::optional<std::size_t> index_;
};

class DeleteTaskCommand final : public TaskCommand {
public:
	explicit DeleteTaskCommand(std::size_t index) : index_(index) {}

	void execute(task_controller& controller) override {
		log::info("Deleted task {}", index_);
		controller.delete_task(index_);
	}

private:
	std::size_t index_;
};

class CompleteTaskCommand final : public TaskCommand {
public:
	CompleteTaskCommand(std::size_t index, bool completed)
		: index_(index), completed_(completed) {}

	void execute(task_controller& controller) override {
		log::info("Set task {} completion to {}", index_, completed_);
		controller.set_completed(index_, completed_);
	}

private:
	std::size_t index_;
	bool completed_;
};
