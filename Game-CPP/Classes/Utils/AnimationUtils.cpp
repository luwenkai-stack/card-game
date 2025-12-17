#include "AnimationUtils.h"

void AnimationUtils::playMoveTo(Node* node,
    const Vec2& pos,
    float duration,
    const function<void()>& callback) 
{
    if (node == nullptr) {
        cout << "AnimationUtils::playMoveTo: 没有节点可移动" << endl;
        return;
    }
    //停止原来的动作
    node->stopAllActions();

    auto moveAction = MoveTo::create(duration, pos);

    Action *finalAction = moveAction;
    if (callback) {
        auto callAction = CallFunc::create(callback);
        finalAction = Sequence::create(moveAction, callAction, nullptr);
    }
        node->runAction(finalAction);
}