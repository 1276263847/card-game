# 程序设计文档

## 一、架构概述

采用 **MVP + Command + Strategy** 三层架构，严格单向数据流：

```mermaid
graph TB
    subgraph View["View 视图层<br/>(cocos2d::Node)"]
        CS[CardSprite<br/>单牌渲染/动画]
        DV[DeckView<br/>牌局布局/背景]
    end

    subgraph Presenter["Presenter 调度层<br/>(GameScene)"]
        GS[GameScene<br/>触摸分发 · 动画编排 · 组装连线]
    end

    subgraph Logic["Logic 逻辑层<br/>(纯 C++，零引擎依赖)"]
        BL[BoardLogic<br/>列管理/覆盖判定]
        PM[PileManager<br/>堆栈管理]
        UM[UndoManager<br/>撤销栈]
        MR[IMatchRule<br/>匹配策略]
    end

    subgraph Model["Model 数据层<br/>(纯结构体)"]
        CD[Card · GameConfig · Deck]
    end

    subgraph CMD["Commands 命令层"]
        IC[ICommand]
        MC[MatchCommand]
        DC[DrawCommand]
    end

    View -- "触摸事件" --> Presenter
    Presenter -- "查询/操作" --> Logic
    Presenter -- "创建命令" --> CMD
    CMD -- "压入栈" --> UM
    Logic -- "读写" --> Model
    Presenter -- "动画指令" --> View
```

**数据流方向**：View 只产生事件 → Presenter 调用 Logic 计算 → 结果写入 Model → Presenter 指挥 View 更新。Logic/Model 层不依赖任何 cocos2d 头文件。

---

## 二、核心流程

```mermaid
sequenceDiagram
    actor P as 玩家
    participant GS as GameScene<br/>(Presenter)
    participant BL as BoardLogic
    participant MR as IMatchRule
    participant PM as PileManager
    participant CMD as ICommand
    participant UM as UndoManager
    participant DV as DeckView<br/>(View)

    P->>GS: 点击牌面/按钮
    GS->>BL: 查询牌所在列 / 是否可操作
    BL-->>GS: 返回目标牌

    alt 主牌区匹配
        GS->>MR: isMatch(boardCard, discardTop)
        MR-->>GS: true
        GS->>BL: removeCard(col, card)
        GS->>PM: discardPush(card)
        GS->>CMD: new MatchCommand(card, col, flipped, ...)
    else 备用堆抽牌
        GS->>PM: reservePop()
        GS->>PM: discardPush(card)
        GS->>CMD: new DrawCommand(card, idx, ...)
    end

    CMD->>UM: pushCommand(cmd)
    GS->>DV: 运行动画 (MoveTo / Flip / EaseBackIn)
    DV-->>GS: 动画完成回调
    GS->>BL: 自动翻牌 / 清理状态
```

**闭环**：触摸 → 规则判断 → 数据变更 → 命令入栈 → 动画播放 → 状态同步。

---

## 三、扩展说明

**新增玩法规则**：实现 `IMatchRule` 接口（如 `SameSuitRule`），在 `GameScene::init()` 中替换 `_matchRule` 实例即可，Logic/View 层零改动。

**新增操作类型**：实现 `ICommand` 接口（如 `BatchMatchCommand`），在对应操作方法中 `new` 并 `pushCommand`，UndoManager 无需任何修改。
