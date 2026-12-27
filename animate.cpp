#include "animate.h"

QHash<MyObject*,QPointer<QPropertyAnimation>> Animate::moveAnim;
QHash<MyObject*,QPointer<QPropertyAnimation>> Animate::scaleAnim;
QHash<MyObject*,QPointer<QPropertyAnimation>> Animate::opacityAnim;
QHash<MyObject*,Animate::Animation*> Animate::animation;

//注意：：每次调用都意味着要给出完整动画，不能想当然与之前的动画关联（Animate使用指针版除外）
Animate::Animate(MyObject* target):
    anim_m(nullptr), anim_s(nullptr), anim_o(nullptr), anim(nullptr), target(target)
{
    if (!target) return;
    if (!animation.contains(target)) {
        // 同时监听 needToDel 与 QObject::destroyed，确保任意销毁路径都清理干净，绝不残留野指针
        auto cleanup = [target]() {
            if (auto it = moveAnim.find(target); it != moveAnim.end()) {
                if (it.value()) it.value()->stop();
                moveAnim.erase(it);
            }
            if (auto it = scaleAnim.find(target); it != scaleAnim.end()) {
                if (it.value()) it.value()->stop();
                scaleAnim.erase(it);
            }
            if (auto it = opacityAnim.find(target); it != opacityAnim.end()) {
                if (it.value()) it.value()->stop();
                opacityAnim.erase(it);
            }
            if (auto it = animation.find(target); it != animation.end()) {
                delete it.value();
                animation.erase(it);
            }
        };
        QObject::connect(target, &MyObject::needToDel, target, cleanup);
        QObject::connect(target, &QObject::destroyed, cleanup);
    }

    auto ensureAnim = [target](QHash<MyObject*, QPointer<QPropertyAnimation>> &map, const char *prop) -> QPropertyAnimation* {
        QPointer<QPropertyAnimation> ptr = map.value(target);
        if (ptr.isNull()) {
            ptr = new QPropertyAnimation(target, prop, target);
            map.insert(target, ptr);
        }
        return ptr.data();
    };

    anim_m = ensureAnim(moveAnim, "pos");
    anim_s = ensureAnim(scaleAnim, "scale");
    anim_o = ensureAnim(opacityAnim, "opacity");

    if (animation.contains(target)) {
        anim = animation[target];
    } else {
        anim = new Animation();
        animation.insert(target, anim);
    }
}
QPropertyAnimation* Animate::getAnim(enum AnimationType animType){
    switch (animType) {
    case AnimationType::Move:
        return anim_m;
    case AnimationType::Scale:
        return anim_s;
    case AnimationType::Opacity:
        return anim_o;
    default:
        return nullptr;
    }
}
Animate::~Animate(){
    //内存管理留给QT父指针制度
    // delete anim_m;
    // moveAnim.remove(target);
    // delete anim_s;
    // scaleAnim.remove(target);
    // delete anim_o;
    // opacityAnim.remove(target);
}
Animate& Animate::move(QPointF toPos,bool asDir){
    AnimateParam& param = anim->params[AnimationType::Move];
    //暂停动画，防止错乱
    if(anim_m->state() == QAbstractAnimation::Running){
        anim_m->stop();
    }
    //重新设置各项属性
    QPointF currPos = target->pos();

    //分两种情况，toPos是dir或者是dest
    param.toPos = asDir ? currPos + toPos : toPos;

    //
    //可以用速度计算出来（防止 speed <= 0 除零溢出）
    if(param.duration<=0)
    {
        QPointF posVec = param.toPos - currPos;
        const qreal safeSpeed = qMax<qreal>(1.0, param.speed);
        param.duration = std::max(10, qRound(qSqrt(QPointF::dotProduct(posVec, posVec)) / safeSpeed) * 1000);// p/s
    }

    anim_m->setStartValue(currPos);
    anim_m->setEndValue(param.toPos);
    anim_m->setDuration(param.duration);
    anim_m->setEasingCurve(param.shape);

    if (anim_m->state() == QAbstractAnimation::Paused) {
        // qDebug()<<"pause resume"<<currPos;
        anim_m->resume();
    } else if(anim_m->state() == QAbstractAnimation::Stopped) {
        // qDebug()<<"stop resume"<<currPos;
        anim_m->start();
    }
    param.duration = 0;//确保下次用speed计算
    return *this;
}
Animate& Animate::scale(qreal toScale){
    AnimateParam& param = anim->params[AnimationType::Scale];
    //暂停动画，防止错乱
    if(anim_s->state() == QAbstractAnimation::Running){
        anim_s->pause();
    }
    //重新设置各项属性
    qreal currScale = target->scale();
    param.toScale = toScale;

    if (anim_s->state() == QAbstractAnimation::Running) {
        //动画正在运行,直接更新属性，不停止
        anim_s->setEndValue(param.toScale);
        anim_s->setDuration(param.duration);
        anim_s->setEasingCurve(param.shape);
    } else  {
        //从头开始
        anim_s->setStartValue(currScale);
        anim_s->setEndValue(param.toScale);
        anim_s->setDuration(param.duration);
        anim_s->setEasingCurve(param.shape);

        anim_s->start();
    }
    return *this;
}
Animate& Animate::fade(qreal toOpacity){
    AnimateParam& param = anim->params[AnimationType::Opacity];
    //暂停动画，防止错乱
    if(anim_o->state() == QAbstractAnimation::Running){
        anim_o->pause();
    }
    //重新设置各项属性
    param.toOpacity = toOpacity;
    qreal currOpacity = target->opacity();

    if (anim_o->state() == QAbstractAnimation::Running) {
        //动画正在运行,直接更新属性，不停止
        anim_o->setEndValue(param.toOpacity);
        anim_o->setDuration(param.duration);
        anim_o->setEasingCurve(param.shape);
    } else  {
        //从头开始
        anim_o->setStartValue(currOpacity);
        anim_o->setEndValue(param.toOpacity);
        anim_o->setDuration(param.duration);
        anim_o->setEasingCurve(param.shape);

        anim_o->start();
    }
    return *this;
}


Animate& Animate::replace(){
    return *this;
}
Animate& Animate::shape(enum AnimationType animType,QEasingCurve::Type shape){
    if(animType != AnimationType::All)
    {
        AnimateParam& param = anim->params[animType];
        param.shape = shape;
    }
    return *this;
}

Animate& Animate::speed(enum AnimationType animType,qreal speed){
    if(animType != AnimationType::All)
    {
        AnimateParam& param = anim->params[animType];
        param.speed = speed;
    }
    return *this;
}
Animate& Animate::duration(enum AnimationType animType,int duration){

    if(animType != AnimationType::All)
    {
        AnimateParam& param = anim->params[animType];
        param.duration = duration;
    }
    return *this;
}

Animate& Animate::finish(enum AnimationType animType,std::function<void(bool)> func){
    AnimateParam& param = anim->params[animType];
    param.finished = func;
    QPropertyAnimation* animInst = getAnim(animType);
    if (animInst) {
        QObject::disconnect(animInst, &QPropertyAnimation::finished, nullptr, nullptr);
        QObject::connect(animInst, &QPropertyAnimation::finished, animInst, [animType, func,animInst]() {
            QObject::disconnect(animInst, &QPropertyAnimation::finished, nullptr, nullptr);//一次性
            func(true);
        });
    }

    return *this;
}
Animate& Animate::finish(enum AnimationType animType,std::function<void(void)> func){
    return finish(animType, [func](bool) {
        if (func) {
            func();
        }
    });
}

Animate& Animate::pause(enum AnimationType animType){
    //停止动画
    switch (animType) {

    case AnimationType::Move:
        if(anim_m->state() == QAbstractAnimation::Running)
        {
            anim_m->pause();
            // paused
        }
        break;
    case AnimationType::Scale:
        if(anim_s->state() == QAbstractAnimation::Running)
        anim_s->pause();
        break;
    case AnimationType::Opacity:
        if(anim_o->state() == QAbstractAnimation::Running)
        anim_o->pause();
        break;
    case AnimationType::All:
        this->pause(AnimationType::Move);
        this->pause(AnimationType::Scale);
        this->pause(AnimationType::Opacity);
        break;
    default:
        break;
    }
    return *this;
}
Animate& Animate::stop(enum AnimationType animType){
    //停止动画
    switch (animType) {
    case AnimationType::Move:
        if(anim_m->state() == QAbstractAnimation::Running)
            anim_m->stop();
        break;
    case AnimationType::Scale:
        if(anim_s->state() == QAbstractAnimation::Running)
            anim_s->stop();
        break;
    case AnimationType::Opacity:
        if(anim_o->state() == QAbstractAnimation::Running)
            anim_o->stop();
        break;
    case AnimationType::All:
        this->stop(AnimationType::Move);
        this->stop(AnimationType::Scale);
        this->stop(AnimationType::Opacity);
        break;
    default:
        break;
    }
    return *this;
}
Animate& Animate::resume(enum AnimationType animType){
    // 仅恢复处于 Paused 状态的对应动画（绝不误启动原本 Stopped 的动画）
    switch (animType) {
    case AnimationType::Move:
        if(anim_m->state() == QAbstractAnimation::Paused)
            anim_m->resume();
        break;
    case AnimationType::Scale:
        if(anim_s->state() == QAbstractAnimation::Paused)
            anim_s->resume();
        break;
    case AnimationType::Opacity:
        if(anim_o->state() == QAbstractAnimation::Paused)
            anim_o->resume();
        break;
    case AnimationType::All:
        this->resume(AnimationType::Move);
        this->resume(AnimationType::Scale);
        this->resume(AnimationType::Opacity);
        break;
    default:
        break;
    }
    return *this;
}
Animate& Animate::trigger(enum AnimationType animType,std::function<void(void)> functor){

    if(target){
        functor();
    }
    return *this;
}
