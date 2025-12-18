#ifndef UNDO_MANAGER_HPP
#define UNDO_MANAGER_HPP

#include <vector>
#include <memory>
#include <functional>
#include <string>

// Command interface
class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual std::string description() const = 0;
};

class UndoManager {
public:
    void executeCommand(std::shared_ptr<Command> command) {
        command->execute();
        undoStack.push_back(command);
        // Clear redo stack when a new command is executed
        redoStack.clear();
    }

    bool canUndo() const {
        return !undoStack.empty();
    }

    bool canRedo() const {
        return !redoStack.empty();
    }

    void undo() {
        if (canUndo()) {
            auto command = undoStack.back();
            undoStack.pop_back();
            command->undo();
            redoStack.push_back(command);
        }
    }

    void redo() {
        if (canRedo()) {
            auto command = redoStack.back();
            redoStack.pop_back();
            command->execute();
            undoStack.push_back(command);
        }
    }

    void clearHistory() {
        undoStack.clear();
        redoStack.clear();
    }

    std::vector<std::string> getUndoHistory() const {
        std::vector<std::string> history;
        for (const auto& cmd : undoStack) {
            history.push_back(cmd->description());
        }
        return history;
    }

private:
    std::vector<std::shared_ptr<Command>> undoStack;
    std::vector<std::shared_ptr<Command>> redoStack;
};

#endif // UNDO_MANAGER_HPP