# Execute Command: a custom Blueprint K2 node

![The demo level: the agent hacks the terminal to open the door](Docs/demo.jpg)

A small Unreal Engine project with a custom Blueprint node, **Execute Command**. Pick a command class and the node:

- lists only commands in the class picker,
- shows the class's `Expose on Spawn` properties as pins,
- creates the command, sets its properties and runs it,
- fires **On Completed** (with **Success**) when the command finishes.

At compile time the node replaces itself with ordinary Blueprint nodes (`UK2Node::ExpandNode`).

## Tutorial

- **Video (Arabic):** [Extending Unreal Blueprints with Custom K2 Nodes](https://youtu.be/wngDelXhSuY). The code and the text on screen are in English.
- **Written tutorial (English):** [Epic Developer Community](https://dev.epicgames.com/community/learning/tutorials/PW0dR/unreal-engine-extending-unreal-blueprints-with-custom-k2-nodes)

## Requirements

- Unreal Engine 5.9
- A C++ toolchain for Unreal (on Windows: Visual Studio with the C++ game development workload)

## Open and build

1. Clone or download the repository.
2. Double-click `ExecuteCommandDemo.uproject` and choose **Yes** when Unreal offers to build the missing modules.
   Or right-click the file, choose **Generate Visual Studio project files**, and build the `ExecuteCommandDemoEditor` target.
3. The demo level, `/Game/Demo/L_Demo`, opens. Press **Play**.

The agent walks to the terminal, hacks it, the door opens, and it collects the item. In the Level Blueprint, set **Success Chance** on Hack Terminal to `0` to see the other branch: the alarm strip turns red and the door stays closed.

## Use the node

In an event graph, right-click and choose **Commands > Execute Command**, then pick a class.

- **Then** continues right after the command starts.
- **On Completed** fires when it finishes, and **Success** says how it went.
- **Outer** is optional; without it the Blueprint itself (`self`) is used.
- The node isn't offered in functions, because it needs an event to hear the command finish.

### Make your own command

- **Blueprint:** make a Blueprint with the parent class `Command`, implement the **Execute** event and call **Finish Command** exactly once when it's done.
- **C++:** derive from `UCommand`, override `NativeExecute` and call `FinishCommand` exactly once.

Variables marked **Instance Editable** and **Expose on Spawn** become pins on the node.

## What's in it

| Folder | What |
|---|---|
| `Plugins/CommandSystem/Source/CommandSystem` | Runtime module: the command base class, the commands, and the subsystem that keeps running commands alive |
| `Plugins/CommandSystem/Source/CommandSystemEditor` | The K2 node (module type `UncookedOnly`): start with `K2Node_ExecuteCommand.cpp` |
| `Source/ExecuteCommandDemo` | The demo's character |
| `Content/Demo` | The demo level, made of engine shapes |

To use the node in your own project, copy `Plugins/CommandSystem` into its `Plugins` folder and build.

## License

MIT, see [LICENSE](LICENSE).
