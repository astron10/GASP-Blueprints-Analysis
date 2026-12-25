# Phase3H-4A — BlendStack Compatibility

- 对现有 `HyperMotionMatchingTypes.h`、`HyperMotionMatchingAnimInstance.h`、Component 头文件只读检查：当前 HyperAnimationSystem **没有 BlendStackInputs/Previous_BlendStackInputs 数据结构或消费节点**（当前正式 ABP 仅有 MotionMatching→PoseHistory→OffsetRootBone→Root 4节点；无官方 BlendStack AnimGraph）。本阶段未实现/未新增任何 BlendStack C++ 结构（避免未验证类型/默认值的虚假契约）。
- 官方已确认字段（R3/R2 证据）：Anim、Loop、StartTime、BlendTime、BlendProfile、Tags、BlendCurve。官方实际写入逻辑（SetBlendStackAnimFromChooser）：Anim/Loop/StartTime/BlendTime/BlendProfile/Tags；Previous_BlendStackInputs=BlendStackInputs 缓存；BlendCurve 未在68个官方函数有写入，CDO 默认 Linear，**来源 UNRESOLVED**。未臆造 Chooser 输出字段。
- 兼容决策：待后续实现官方 BlendStack 时再新增带正确 Engine 类型（Anim 引用类、BlendProfile 类、BlendCurve enum、Tags 容器）的 FHyperBlendStackInputs，并保持默认 Linear + Previous cache 的赋值语义；本阶段按任务范围不移植完整 BlendStack AnimGraph、不改正式 ABP。
- 结论：契约核对完成（Hyper 无现有可复用结构，缺少字段）；C++ 未新增结构，BlendCurve 仍 UNRESOLVED，本阶段不伪称 BlendStack 已实现。
