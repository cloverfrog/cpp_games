#ifndef _STATE_NODE_H_
#define _STATE_NODE_H_

namespace HollowKatana {
class StateNode {
public:
    StateNode() = default;
    virtual ~StateNode() = default;

    virtual void onEnter() { }
    virtual void onUpdate(float /*delta*/) { }
    virtual void onExit() { }

private:
};
} // namespace HollowKatana

#endif // _STATE_NODE_H_
