
# Creatworld 引擎技术分析文档

## 1. 代码的逻辑与功能

Creatworld 是一个极简的单头文件 C++ 2D 游戏引擎，专为 Windows 平台设计。它提供了完整的游戏开发基础功能，包括：

### 核心功能模块

#### 图形渲染
- 2D 图形绘制（矩形、椭圆等）
- 纹理加载（支持 BMP、PNG、JPG 格式）
- 双缓冲渲染（避免屏幕闪烁）
- 透明度支持
- 纹理缩放、翻转

#### 音频播放
- 支持 WAV 格式（使用 winmm 库）
- 支持 MP3 格式（使用 MCI 接口）
- 音量控制
- 播放控制（播放、暂停、停止、循环）

#### 输入处理
- 键盘输入（支持按键检测、刚按下检测）
- 鼠标输入（位置、移动、按钮状态）
- 输入状态缓存（用于检测"刚按下"事件）

#### 物理模拟
- 重力系统
- 力和冲量应用
- 摩擦力模拟
- 物理体类型（静态、动态、运动学）

#### 动画系统
- 帧动画（多帧序列）
- 动画状态机（Animator）
- 动画控制（播放、暂停、停止、循环）

#### 粒子效果
- 粒子发射（随机角度、速度）
- 粒子生命周期管理
- 颜色和大小插值
- 重力影响

#### 摄像机系统
- 世界坐标与屏幕坐标转换
- 平滑跟随目标对象
- 摄像机震动效果
- 缩放控制

#### 场景管理
- 多场景支持
- 场景切换（延迟切换）
- 场景生命周期回调（on_enter、on_exit）
- 游戏对象管理

#### 资源管理
- 纹理加载与缓存
- 音频加载与缓存
- 按名称索引查找
- 资源卸载

#### 定时器
- 单次定时器
- 循环定时器
- 回调函数支持

## 2. 核心用途、实现目标、适用场景

### 核心用途
Creatworld 是一个开箱即用的极简 C++ 2D 游戏引擎，让开发者无需复杂配置即可快速开发 Windows 平台的 2D 游戏和互动程序。

### 实现目标
通过单头文件设计和零第三方库依赖，提供一个轻量级但功能完整的游戏开发框架，降低学习曲线和开发门槛。

### 适用场景
- 快速开发 2D 小游戏（如贪吃蛇、俄罗斯方块、平台跳跃等）
- 互动教学演示（游戏开发课程、编程教学）
- 游戏原型验证（快速验证游戏概念）
- 学习游戏引擎开发原理（代码简洁，易于理解）
- 计算机专业毕业设计
- 互动艺术装置
- 物理模拟和粒子演示

## 3. 模块/函数/类说明

### 引擎核心模块（Creatworld.hpp）

#### 数学库

##### vec2（2D 向量）
**位置**：Creatworld.hpp:60-90

**作用**：表示 2D 空间中的点、方向、速度等

**主要方法**：
- 基本运算：`operator+`, `operator-`, `operator*`, `operator/`
- 长度计算：`length()`, `length_sq()`
- 归一化：`normalized()`
- 点积：`dot()`
- 叉积：`cross()`
- 距离：`distance()`
- 插值：`lerp()`
- 旋转：`rotate()`
- 静态常量：`zero()`, `one()`, `up()`, `down()`, `left()`, `right()`

##### vec3（3D 向量）
**位置**：Creatworld.hpp:92-104

**作用**：表示 3D 空间中的点、方向（引擎中使用较少）

#### 颜色系统

##### color（颜色结构体）
**位置**：Creatworld.hpp:107-152

**作用**：表示 RGBA 颜色

**主要方法**：
- 转换：`to_rgb()`, `to_argb()`
- 运算：`operator*`（颜色强度）
- 插值：`lerp()`
- 静态常量：`red()`, `green()`, `blue()`, `black()`, `white()`, `yellow()`, `cyan()`, `magenta()`, `orange()`, `purple()`, `gray()`, `pink()`, `transparent()`
- HSV 转换：`from_hsv()`

#### 矩形

##### rect（矩形结构体）
**位置**：Creatworld.hpp:155-180

**作用**：表示 2D 矩形区域（位置 x,y 和尺寸 w,h）

**主要方法**：
- 包含检测：`contains()`
- 相交检测：`intersects()`
- 获取交集：`get_intersection()`
- 获取中心：`center()`
- 扩展：`expand()`

#### 音频系统

##### sound（音频类）
**位置**：Creatworld.hpp:185-367

**作用**：加载和播放音频文件（WAV 和 MP3）

**主要方法**：
- `load()`：加载音频文件
- `play()`：播放音频（支持音量和循环）
- `stop()`：停止播放
- `pause()`：暂停
- `resume()`：继续
- `set_volume()`：设置音量
- `is_playing()`：检查是否正在播放

**内部实现**：
- WAV 格式：使用 `waveOut*` 系列 API
- MP3 格式：使用 MCI 接口，先写入临时文件再播放

#### 纹理系统

##### texture（纹理类）
**位置**：Creatworld.hpp:370-587

**作用**：加载和管理 2D 纹理图像

**主要方法**：
- `load()`：加载纹理文件（支持 BMP、PNG、JPG）
- `create_solid()`：创建纯色纹理
- `create_gradient()`：创建渐变纹理
- `create_checker()`：创建棋盘格纹理
- `draw()`：绘制纹理到 HDC
- `draw_alpha()`：带透明度绘制
- `draw_scaled()`：缩放绘制
- `set_pixel()`, `get_pixel()`：像素操作
- `fill()`：填充颜色
- `flip_horizontal()`, `flip_vertical()`：翻转
- `get_width()`, `get_height()`：获取尺寸
- `get_pixels()`：获取原始像素数组

**内部实现**：
- BMP 格式：手动解析文件头
- PNG/JPG 格式：使用 GDI+ 库加载

#### 动画系统

##### animation_frame（动画帧结构体）
**位置**：Creatworld.hpp:590-594

**作用**：表示单个动画帧

**字段**：
- `tex`：帧纹理
- `duration`：帧持续时间（秒）
- `source_rect`：源矩形（用于精灵表）

##### animation（动画类）
**位置**：Creatworld.hpp:596-642

**作用**：管理帧动画序列

**主要方法**：
- `add_frame()`：添加帧
- `update()`：更新动画状态（根据时间推进帧）
- `draw()`：绘制当前帧
- `play()`：开始播放
- `stop()`：停止并重置
- `pause()`：暂停
- `restart()`：重新开始
- `get_name()`：获取动画名称
- `get_frame_count()`：获取帧数

##### animator（动画控制器）
**位置**：Creatworld.hpp:644-671

**作用**：管理多个动画状态，实现状态机

**主要方法**：
- `add_animation()`：添加动画
- `play()`：切换到指定动画
- `update()`：更新当前动画
- `draw()`：绘制当前动画
- `get_current()`：获取当前动画

#### 粒子系统

##### particle（粒子结构体）
**位置**：Creatworld.hpp:674-726

**作用**：表示单个粒子

**主要方法**：
- `init()`：初始化粒子（位置、速度、颜色、生命周期、大小）
- `update()`：更新粒子状态（位置、速度、生命周期）
- `draw()`：绘制粒子（颜色和大小插值）

**字段**：
- `position`：位置
- `velocity`：速度
- `acceleration`：加速度（默认向下重力）
- `start_color`, `end_color`：起始和结束颜色
- `life`, `max_life`：剩余和最大生命周期
- `size`, `start_size`, `end_size`：当前、起始和结束大小
- `active`：是否活跃

##### particle_system（粒子系统类）
**位置**：Creatworld.hpp:728-764

**作用**：管理粒子集合，提供发射接口

**主要方法**：
- `emit()`：发射粒子（位置、数量、颜色范围、速度范围、生命周期范围）
- `update()`：更新所有粒子，移除已死亡的
- `draw()`：绘制所有活跃粒子
- `clear()`：清除所有粒子
- `count()`：获取活跃粒子数量

#### 物理系统

##### physics_body（物理体结构体）
**位置**：Creatworld.hpp:767-777

**作用**：表示游戏对象的物理属性

**字段**：
- `body_type`：类型（STATIC 静态、DYNAMIC 动态、KINEMATIC 运动学）
- `velocity`：速度
- `acceleration`：加速度
- `mass`：质量
- `restitution`：弹性系数
- `friction`：摩擦系数
- `use_gravity`：是否受重力影响
- `is_sleeping`：是否休眠（暂时未使用）

##### physics_world（物理世界类）
**位置**：Creatworld.hpp:958-1002

**作用**：管理所有物理体，执行物理模拟

**主要方法**：
- `add_body()`：添加物理体
- `remove_body()`：移除物理体
- `update()`：更新所有物理体（重力、摩擦力、速度积分）
- `apply_force()`：应用力（持续）
- `apply_impulse()`：应用冲量（瞬时）
- `set_gravity()`, `get_gravity()`：设置和获取重力

**物理模拟流程**：
1. 应用重力（如果 `use_gravity` 为 true）
2. 速度 += 加速度 × dt
3. 应用摩擦力（如果有速度）
4. 位置 += 速度 × dt
5. 重置加速度为 0

#### 摄像机系统

##### camera（摄像机类）
**位置**：Creatworld.hpp:781-830, 1375-1386

**作用**：管理视角，提供坐标转换

**主要方法**：
- `update()`：更新摄像机状态（跟随、震动衰减）
- `world_to_screen()`：世界坐标转屏幕坐标（应用缩放、震动）
- `screen_to_world()`：屏幕坐标转世界坐标
- `follow()`：设置跟随目标和平滑速度
- `shake()`：设置震动强度和持续时间
- `set_position()`, `set_zoom()`, `move()`：位置和缩放控制
- `get_position()`, `get_zoom()`, `get_viewport()`：获取属性

**跟随逻辑**：
```cpp
position.x += (target_pos.x - position.x) * smooth_speed;
position.y += (target_pos.y - position.y) * smooth_speed;
```

**震动逻辑**：
- 震动期间，坐标转换时添加随机偏移
- 震动持续时间递减，结束后强度归零

#### 定时器

##### timer（定时器类）
**位置**：Creatworld.hpp:833-858

**作用**：执行延迟或周期性任务

**主要方法**：
- `update()`：更新定时器时间，触发回调
- `stop()`：停止定时器
- `start()`：启动/重置定时器
- `is_active()`：检查是否激活

**字段**：
- `duration`：持续时间
- `current_time`：当前时间
- `repeat`：是否重复
- `active`：是否激活
- `callback`：回调函数

#### 资源管理器

##### resource_manager（资源管理器类）
**位置**：Creatworld.hpp:861-915

**作用**：管理纹理和音频资源，提供缓存

**主要方法**：
- `load_texture()`：加载纹理并缓存
- `load_sound()`：加载音频并缓存
- `get_texture()`：获取缓存的纹理
- `get_sound()`：获取缓存的音频
- `unload_texture()`：卸载纹理
- `unload_sound()`：卸载音频
- `clear()`：清除所有资源

**内部实现**：
- 使用 `std::unordered_map<std::string, texture*>` 存储纹理
- 使用 `std::unordered_map<std::string, sound*>` 存储音频
- 按名称索引，快速查找

#### 游戏对象

##### game_object（游戏对象基类）
**位置**：Creatworld.hpp:922-956

**作用**：所有游戏对象的基类，提供基本属性和方法

**字段**：
- `position`：位置
- `velocity`：速度
- `width`, `height`：尺寸
- `active`：是否活跃
- `object_color`：颜色
- `user_data`：用户数据指针
- `current_scene`：所属场景
- `physics`：物理体组件
- `animator`：动画控制器组件
- `tag`：标签

**主要方法**：
- `start()`：开始时调用（虚函数，可重写）
- `update()`：每帧更新（默认更新位置和动画）
- `draw()`：绘制（默认绘制矩形和动画）
- `on_collision()`：碰撞时调用（虚函数，需要额外碰撞检测）
- `get_component<>()`：获取组件（目前只支持 physics_body）

#### 场景管理

##### scene（场景类）
**位置**：Creatworld.hpp:1013-1062

**作用**：管理一组游戏对象，提供生命周期回调

**字段**：
- `name`：场景名称
- `objects`：当前活跃对象列表
- `pending_add`：待添加对象列表
- `pending_remove`：待删除对象列表

**主要方法**：
- `on_enter()`：进入场景时调用（虚函数）
- `on_exit()`：离开场景时调用（虚函数）
- `on_update()`：场景更新（虚函数，在对象更新后调用）
- `on_draw()`：场景绘制（虚函数，在对象绘制后调用）
- `add_object()`：添加对象（加入待添加列表）
- `remove_object()`：移除对象（加入待删除列表）
- `update()`：更新场景（处理待添加/删除，更新所有对象）
- `draw()`：绘制场景（绘制所有对象）
- `clear()`：清除所有对象
- `get_name()`：获取场景名称
- `get_objects()`：获取对象列表

**场景更新流程**：
1. 将待添加列表中的对象加入活跃列表
2. 从活跃列表中移除待删除列表中的对象并删除
3. 更新所有活跃对象
4. 调用 `on_update()`

#### 输入系统

##### input_system（输入系统类）
**位置**：Creatworld.hpp:1072-1103

**作用**：管理键盘和鼠标输入状态

**字段**：
- `keys`：当前帧按键状态
- `prev_keys`：上一帧按键状态
- `mouse_pos`：当前鼠标位置
- `mouse_buttons`：当前帧鼠标按钮状态
- `prev_mouse_buttons`：上一帧鼠标按钮状态
- `mouse_delta`：鼠标移动增量
- `last_mouse_pos`：上一帧鼠标位置

**主要方法**：
- `update()`：更新输入状态（复制当前到上一帧，计算鼠标增量）
- `set_key()`：设置按键状态
- `set_mouse_pos()`：设置鼠标位置
- `set_mouse_button()`：设置鼠标按钮状态
- `get_key()`：获取按键是否按下
- `get_key_down()`：获取按键是否刚按下（当前按下，上一帧未按下）
- `get_key_up()`：获取按键是否刚释放（当前未按下，上一帧按下）
- `get_mouse_button()`：获取鼠标按钮是否按下
- `get_mouse_button_down()`：获取鼠标按钮是否刚按下
- `get_mouse_position()`：获取鼠标位置
- `get_mouse_delta()`：获取鼠标移动增量

#### 引擎核心

##### engine（引擎核心类）
**位置**：Creatworld.hpp:1106-1386

**作用**：引擎的主控制器，协调所有子系统

**字段**：
- `hwnd`：窗口句柄
- `back_dc`：后台 DC（双缓冲）
- `back_bitmap`：后台位图
- `screen_width`, `screen_height`：屏幕尺寸
- `running`：是否运行
- `window_title`：窗口标题
- `scenes`：场景列表
- `current_scene`：当前场景
- `next_scene`：下一场景（用于延迟切换）
- `timers`：定时器列表
- `particle_sys`：粒子系统
- `physics_world_obj`：物理世界
- `main_camera`：主摄像机
- `resources`：资源管理器
- `input_sys`：输入系统
- `freq`, `last_time`：高精度计时器
- `delta_time`：帧间隔时间
- `fps`：帧率
- `frame_count`：帧计数
- `fps_timer`：帧率计时器

**主要方法**：
- `on_start()`：启动时调用（虚函数）
- `on_update()`：每帧更新（虚函数，在子系统更新后调用）
- `on_draw()`：每帧绘制（虚函数，在场景绘制后调用）
- `start()`：启动引擎（创建窗口，初始化子系统）
- `run()`：主循环
- `stop()`：停止引擎
- `shutdown()`：清理资源

**场景管理方法**：
- `add_scene()`：添加场景
- `switch_scene()`：切换场景（延迟到下一帧）
- `get_current_scene()`：获取当前场景

**对象管理方法**：
- `add_object()`：添加对象到当前场景
- `remove_object()`：从当前场景移除对象
- `get_objects_with_tag()`：按标签获取对象
- `get_objects<>()`：按类型获取对象

**其他方法**：
- `set_timer()`：创建定时器
- `emit_particles()`：发射粒子
- `add_physics_body()`：添加物理体
- `apply_force()`：应用力
- `apply_impulse()`：应用冲量
- `get_camera()`：获取摄像机
- `set_camera_target()`：设置摄像机跟随目标
- `shake_camera()`：震动摄像机
- `get_resources()`：获取资源管理器
- `is_key_pressed()`：检测按键是否按下
- `is_key_just_pressed()`：检测按键是否刚按下
- `get_mouse_position()`：获取鼠标位置
- `is_mouse_button_pressed()`：检测鼠标按钮是否按下
- `get_screen_width()`, `get_screen_height()`：获取屏幕尺寸
- `get_delta_time()`：获取帧间隔时间
- `get_fps()`：获取帧率
- `get_window_handle()`：获取窗口句柄
- `get_back_buffer()`：获取后台 DC

**内部私有方法**：
- `window_proc()`：窗口过程（静态回调）
- `create_window()`：创建窗口
- `process_events()`：处理 Windows 消息
- `update_scene()`：更新场景（处理场景切换）
- `render()`：渲染（双缓冲）

### 执行流程/运行顺序

#### 1. 初始化阶段

**顺序**：
1. 创建 `gdiplus_init` 对象 → 初始化 GDI+
2. 创建游戏类实例（继承自 `engine`）
3. 调用 `engine::start(width, height, title)`：
   - 调用 `create_window()`：
     - 注册窗口类
     - 创建窗口
     - 设置窗口用户数据（指向 engine 实例）
     - 创建双缓冲 DC 和位图
     - 创建主摄像机
     - 设置全局 `g_engine` 指针
   - 启动高精度计时器
   - 设置 `running = true`
   - 调用 `on_start()` → 用户自定义初始化
4. 调用 `engine::run()` → 进入主循环

#### 2. 主循环（`engine::run()`）

**每帧执行顺序**：
1. 计算 `delta_time`（帧间隔时间）
   - 使用 `QueryPerformanceCounter` 获取当前时间
   - 计算与上一帧的时间差
   - 限制最大 `delta_time` 为 0.033 秒（约 30 FPS）
2. 更新 FPS 计数器：
   - `frame_count++`
   - `fps_timer += delta_time`
   - 如果 `fps_timer >= 1.0`：
     - 计算 `fps = frame_count / fps_timer`
     - 重置计数器
     - 更新窗口标题显示 FPS
3. 更新输入系统：
   - `input_sys.update()` → 复制当前状态到上一帧，计算鼠标增量
4. 处理 Windows 消息：
   - `process_events()` → 调用 `PeekMessage`, `TranslateMessage`, `DispatchMessage`
   - 窗口过程 `window_proc()` 处理消息：
     - `WM_DESTROY` → 退出循环
     - `WM_KEYDOWN/WM_KEYUP` → 更新输入系统按键状态
     - `WM_MOUSEMOVE` → 更新输入系统鼠标位置
     - `WM_LBUTTONDOWN/WM_LBUTTONUP` 等 → 更新输入系统鼠标按钮状态
5. 更新摄像机：
   - `main_camera->update(delta_time)` → 处理跟随和震动
6. 更新物理世界：
   - `physics_world_obj.update(delta_time)` → 应用重力、摩擦力，更新位置
7. 更新场景：
   - `update_scene()`：
     - 如果有 `next_scene`：
       - 调用 `current_scene->on_exit()`
       - `current_scene = next_scene`
       - 调用 `current_scene->on_enter()`
       - `next_scene = nullptr`
     - 调用 `current_scene->update(delta_time)` → 场景更新
8. 更新粒子系统：
   - `particle_sys.update(delta_time)` → 更新粒子，移除已死亡的
9. 更新定时器：
   - 遍历 `timers` 列表，调用 `timer->update(delta_time)`
   - 移除不再活跃的定时器
10. 调用用户自定义更新：
    - `on_update(delta_time)` → 虚函数，用户可重写
11. 渲染：
    - `render()`：
      - 清除后台 DC（黑色填充）
      - 如果有主摄像机：
        - 保存旧的世界变换
        - 设置摄像机变换（缩放和平移）
        - 绘制当前场景
        - 绘制粒子系统
        - 调用 `on_draw(back_dc)`
        - 恢复旧的世界变换
      - 否则：
        - 直接绘制场景、粒子，调用 `on_draw`
      - 绘制 FPS 文本
      - 使用 `BitBlt` 将后台 DC 复制到屏幕 DC
12. 休眠 1ms：
    - `Sleep(1)` → 让出 CPU，避免 100% 占用

#### 3. 场景更新流程（`scene::update()`）

**顺序**：
1. 处理待添加对象：
   - 将 `pending_add` 列表中的对象加入 `objects` 列表
   - 清空 `pending_add`
2. 处理待删除对象：
   - 遍历 `pending_remove` 列表
   - 从 `objects` 列表中找到并移除
   - 删除对象
   - 清空 `pending_remove`
3. 更新活跃对象：
   - 遍历 `objects` 列表
   - 如果对象 `active` 为 true，调用 `obj->update(dt)`
4. 调用场景自定义更新：
   - `on_update(dt)` → 虚函数，用户可重写

#### 4. 场景渲染流程（`scene::draw()`）

**顺序**：
1. 绘制活跃对象：
   - 遍历 `objects` 列表
   - 如果对象 `active` 为 true，调用 `obj->draw(hdc)`
2. 调用场景自定义绘制：
   - `on_draw(hdc)` → 虚函数，用户可重写

#### 5. 游戏对象更新流程（`game_object::update()`）

**默认实现**：
1. 更新位置：`position += velocity * dt`
2. 更新动画：`animator.update(dt)`

#### 6. 游戏对象渲染流程（`game_object::draw()`）

**默认实现**：
1. 创建矩形：`{(int)position.x, (int)position.y, (int)position.x + width, (int)position.y + height}`
2. 创建画刷：`CreateSolidBrush(object_color.to_rgb())`
3. 填充矩形：`FillRect(hdc, &r, brush)`
4. 删除画刷：`DeleteObject(brush)`
5. 绘制动画：`animator.draw(hdc, (int)position.x, (int)position.y)`

### 贪吃蛇游戏示例（test.cpp）

#### 类结构

##### SnakePart（蛇身节）
**位置**：test.cpp:7-21

**作用**：表示蛇的一个节（头或身体）

**构造函数**：
- 设置尺寸：`width = 20, height = 20`
- 设置位置
- 设置颜色：头为亮绿 `color(0, 255, 0)`，身体为暗绿 `color(0, 180, 0)`
- 设置标签：头为 `"snake_head"`，身体为 `"snake_body"`

##### Food（食物）
**位置**：test.cpp:24-41

**作用**：表示蛇的食物

**构造函数**：
- 设置尺寸：`width = 16, height = 16`
- 设置位置：`(x+2, y+2)`（居中在网格内）
- 设置颜色：红色 `color(255, 50, 50)`
- 设置标签：`"food"`

**重写方法**：
- `draw(HDC hdc)` → 绘制椭圆（圆形食物），而非默认矩形

##### GameBackground（游戏背景）
**位置**：test.cpp:44-78

**作用**：绘制游戏区域背景

**字段**：
- `startX`, `startY`：起始坐标
- `gridW`, `gridH`：网格尺寸（列数、行数）
- `cellSize`：单元格大小

**重写方法**：
- `draw(HDC hdc)` → 绘制：
  1. 深色背景填充
  2. 边框
  3. 网格线

##### GameScene（游戏场景）
**位置**：test.cpp:81-287

**作用**：管理贪吃蛇游戏的逻辑

**字段**：
- `snake`：蛇身节列表
- `direction`：当前方向（0=右, 1=下, 2=左, 3=上）
- `nextDir`：下一方向（用于避免同一帧内多次切换）
- `moveTimer`：移动定时器
- `moveDelay`：移动间隔（秒）
- `score`：分数
- `gameOver`：游戏结束标志
- `startX`, `startY`：网格起始坐标
- `cellSize`：单元格大小
- `gridW`, `gridH`：网格尺寸

**主要方法**：

##### 坐标转换方法
- `toGridX(px)` → 屏幕坐标转网格 X
- `toGridY(py)` → 屏幕坐标转网格 Y
- `toScreenX(gx)` → 网格 X 转屏幕坐标
- `toScreenY(gy)` → 网格 Y 转屏幕坐标

##### `on_enter()`
**位置**：test.cpp:105-111

**作用**：进入场景时初始化

**执行顺序**：
1. 添加背景对象
2. 调用 `initSnake()` 初始化蛇
3. 调用 `spawnFood()` 生成食物

##### `initSnake()`
**位置**：test.cpp:113-137

**作用**：初始化蛇

**执行顺序**：
1. 移除所有现有的蛇对象
2. 清空 `snake` 列表
3. 计算网格中心
4. 创建蛇头并添加到场景和列表
5. 创建 2 节身体（向左延伸）并添加
6. 重置方向、定时器、游戏结束标志、分数

##### `spawnFood()`
**位置**：test.cpp:139-171

**作用**：生成食物

**执行顺序**：
1. 收集所有被蛇占用的格子坐标
2. 遍历整个网格，找出所有空闲格子
3. 如果没有空闲格子 → `gameOver = true`
4. 否则：
   - 随机选择一个空闲格子
   - 创建食物对象并添加到场景

##### `moveSnake()`
**位置**：test.cpp:173-240

**作用**：移动蛇

**执行顺序**：
1. `direction = nextDir` → 应用下一方向
2. 获取蛇头当前网格坐标
3. 根据方向计算新位置：
   - 0（右）→ `newGx++`
   - 1（下）→ `newGy++`
   - 2（左）→ `newGx--`
   - 3（上）→ `newGy--`
4. 检查是否吃到食物：
   - 获取所有 `"food"` 标签的对象
   - 检查新位置是否与食物位置重合
   - 如果吃到：
     - 移除食物对象
     - `score++`
     - 如果分数是 5 的倍数且当前 `moveDelay > 0.08` → `moveDelay -= 0.008`（速度提升）
     - 设置 `ate = true`
5. 创建新头部并添加到场景和 `snake` 列表头部
6. 如果没吃到食物：
   - 移除尾部对象
   - 从 `snake` 列表弹出尾部
7. 如果吃到食物：
   - 调用 `spawnFood()` 生成新食物
8. 更新颜色：
   - 新头部 → 亮绿
   - 其他 → 暗绿
9. 碰撞检测：
   - 边界检测：如果 `newGx < 0 || newGx >= gridW || newGy < 0 || newGy >= gridH` → `gameOver = true`
   - 自碰撞检测：遍历身体节，如果坐标与新头部重合 → `gameOver = true`
10. 更新窗口标题显示分数

##### `on_update(float dt)`
**位置**：test.cpp:242-267

**作用**：每帧更新游戏逻辑

**执行顺序**：
1. 如果游戏结束：
   - 累计定时器
   - 如果定时器 >= 2 秒：
     - 重置定时器
     - 移除所有食物
     - 调用 `initSnake()` 重置蛇
     - 调用 `spawnFood()` 生成新食物
   - 返回
2. 处理方向输入：
   - 右箭头（VK_RIGHT）且当前方向不是左（2）→ `nextDir = 0`
   - 下箭头（VK_DOWN）且当前方向不是上（3）→ `nextDir = 1`
   - 左箭头（VK_LEFT）且当前方向不是右（0）→ `nextDir = 2`
   - 上箭头（VK_UP）且当前方向不是下（1）→ `nextDir = 3`
3. 更新移动定时器：`moveTimer += dt`
4. 如果 `moveTimer >= moveDelay`：
   - 重置定时器
   - 调用 `moveSnake()` 移动蛇

##### `on_draw(HDC hdc)`
**位置**：test.cpp:269-286

**作用**：绘制游戏 UI

**执行顺序**：
1. 设置背景模式透明
2. 设置文本颜色黄色
3. 绘制分数文本 `"SCORE: X"`
4. 如果游戏结束：
   - 设置文本颜色红色，绘制 `"GAME OVER"`
   - 设置文本颜色灰色，绘制 `"PRESS R TO RESTART"`
5. 设置文本颜色灰色，绘制操作提示 `"Arrow Keys: Move"`

##### SnakeGame（主游戏类）
**位置**：test.cpp:290-299

**作用**：游戏入口

**重写方法**：
- `on_start()` → 初始化：
  1. 初始化随机种子：`srand(GetTickCount())`
  2. 创建 `GameScene` 实例
  3. 添加场景
  4. 切换到 `"GameScene"`

##### WinMain（主函数）
**位置**：test.cpp:301-309

**执行顺序**：
1. 创建 `gdiplus_init` 对象 → 初始化 GDI+
2. 创建 `SnakeGame` 实例
3. 调用 `game.start(800, 600, "贪吃蛇 - Creatworld Engine")`
4. 如果成功：
   - 调用 `game.run()` → 主循环
   - 调用 `game.shutdown()` → 清理
5. 返回 0

## 4. 关键算法/业务逻辑

### 贪吃蛇游戏的关键逻辑

#### 1. 蛇的移动机制

**核心思想**：通过添加新头部和移除尾部来模拟移动

**实现**：
```cpp
void moveSnake() {
    // 1. 计算新头部位置
    int newGx = headGx, newGy = headGy;
    switch (direction) {
        case 0: newGx++; break; // 右
        case 1: newGy++; break; // 下
        case 2: newGx--; break; // 左
        case 3: newGy--; break; // 上
    }
    
    // 2. 创建新头部并添加到列表头部
    SnakePart* newHead = new SnakePart(toScreenX(newGx), toScreenY(newGy), true);
    snake.insert(snake.begin(), newHead);
    
    // 3. 如果没吃到食物，移除尾部
    if (!ate) {
        remove_object(snake.back());
        snake.pop_back();
    }
    // ...
}
```

**定时器控制**：
```cpp
void on_update(float dt) {
    moveTimer += dt;
    if (moveTimer >= moveDelay) {
        moveTimer = 0;
        moveSnake();
    }
}
```

**方向缓冲**：
- 使用 `nextDir` 而非直接修改 `direction`
- 避免同一帧内多次方向切换导致的逻辑错误
- 例如：快速按"右"然后"上"，应该先向右移动一格再向上

**方向限制**：
```cpp
// 不能直接反向
if (g_engine->is_key_just_pressed(VK_RIGHT) && direction != 2) nextDir = 0; // 右，不是左
if (g_engine->is_key_just_pressed(VK_DOWN) && direction != 3) nextDir = 1;  // 下，不是上
if (g_engine->is_key_just_pressed(VK_LEFT) && direction != 0) nextDir = 2;  // 左，不是右
if (g_engine->is_key_just_pressed(VK_UP) && direction != 1) nextDir = 3;    // 上，不是下
```

#### 2. 食物生成机制

**核心思想**：随机选择一个不被蛇占用的格子

**实现**：
```cpp
void spawnFood() {
    // 1. 收集被蛇占用的格子
    std::vector<std::pair<int, int>> occupied;
    for (auto* seg : snake) {
        occupied.push_back({toGridX(seg->position.x), toGridY(seg->position.y)});
    }
    
    // 2. 找出所有空闲格子
    std::vector<std::pair<int, int>> freeCells;
    for (int gy = 0; gy < gridH; gy++) {
        for (int gx = 0; gx < gridW; gx++) {
            bool taken = false;
            for (auto& occ : occupied) {
                if (occ.first == gx && occ.second == gy) {
                    taken = true;
                    break;
                }
            }
            if (!taken) freeCells.push_back({gx, gy});
        }
    }
    
    // 3. 如果没有空闲格子，游戏结束（蛇填满了整个地图）
    if (freeCells.empty()) {
        gameOver = true;
        return;
    }
    
    // 4. 随机选择一个空闲格子
    int idx = rand() % freeCells.size();
    int fx = freeCells[idx].first;
    int fy = freeCells[idx].second;
    
    // 5. 创建食物
    add_object(new Food(toScreenX(fx), toScreenY(fy)));
}
```

**优化点**：
- 遍历整个网格可能在网格很大时效率较低
- 但对于贪吃蛇游戏的典型网格大小（36×26=936 格），完全可以接受

#### 3. 碰撞检测

**边界碰撞**：
```cpp
// 检查新头部是否超出网格
if (newGx < 0 || newGx >= gridW || newGy < 0 || newGy >= gridH) {
    gameOver = true;
}
```

**自碰撞**：
```cpp
// 检查新头部是否与身体节重叠
for (size_t i = 1; i < snake.size(); i++) {
    int bodyGx = toGridX(snake[i]->position.x);
    int bodyGy = toGridY(snake[i]->position.y);
    if (bodyGx == newGx && bodyGy == newGy) {
        gameOver = true;
        break;
    }
}
```

**为什么不需要检测头部与尾部的碰撞**：
- 当蛇移动时，如果没吃到食物，尾部会被移除
- 所以新头部不可能与原来的尾部位置重合
- 但代码仍然检测了所有身体节（包括尾部），这是更安全的做法

#### 4. 吃食物逻辑

**检测**：
```cpp
bool ate = false;
auto foods = g_engine->get_objects_with_tag("food");
for (auto* f : foods) {
    int fgx = toGridX(f->position.x - 2); // 食物有 2 像素偏移
    int fgy = toGridY(f->position.y - 2);
    if (fgx == newGx && fgy == newGy) {
        ate = true;
        remove_object(f);
        score++;
        // 速度提升
        if (score % 5 == 0 && moveDelay > 0.08f) {
            moveDelay -= 0.008f;
        }
        break;
    }
}
```

**处理**：
```cpp
if (!ate) {
    // 没吃到：移除尾部
    remove_object(snake.back());
    snake.pop_back();
} else {
    // 吃到了：不移除尾部（蛇变长），生成新食物
    spawnFood();
}
```

**速度提升机制**：
- 每吃 5 个食物，`moveDelay` 减少 0.008 秒
- 有下限 `0.08` 秒（约 12.5 FPS 的移动速度）
- 增加游戏难度和挑战性

#### 5. 游戏结束与重启

**游戏结束标志**：
```cpp
bool gameOver = false;
```

**触发条件**：
1. 边界碰撞
2. 自碰撞
3. 没有空闲格子生成食物（蛇填满地图）

**游戏结束后的行为**：
```cpp
void on_update(float dt) {
    if (gameOver) {
        static float timer = 0;
        timer += dt;
        if (timer > 2.0f) {
            timer = 0;
            // 自动重置
            auto foods = g_engine->get_objects_with_tag("food");
            for (auto* f : foods) remove_object(f);
            initSnake();
            spawnFood();
        }
        return;
    }
    // ...
}
```

**游戏结束显示**：
```cpp
void on_draw(HDC hdc) {
    if (gameOver) {
        SetTextColor(hdc, RGB(255, 0, 0));
        TextOutA(hdc, ..., "GAME OVER", 9);
        SetTextColor(hdc, RGB(150, 150, 150));
        TextOutA(hdc, ..., "PRESS R TO RESTART", 18);
    }
}
```

### 引擎中的关键算法

#### 1. 双缓冲渲染

**问题**：直接在屏幕 DC 上绘制会导致闪烁

**解决方案**：使用离屏缓冲区（后台 DC）

**实现**：
```cpp
// 初始化时创建
HDC hdc = GetDC(hwnd);
back_dc = CreateCompatibleDC(hdc);
back_bitmap = CreateCompatibleBitmap(hdc, width, height);
SelectObject(back_dc, back_bitmap);
ReleaseDC(hwnd, hdc);
```

**渲染流程**：
```cpp
void render() {
    // 1. 在后台 DC 上绘制
    RECT clear = {0, 0, screen_width, screen_height};
    HBRUSH black = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(back_dc, &clear, black);
    DeleteObject(black);
    
    // 绘制场景、粒子等
    if (current_scene) current_scene->draw(back_dc);
    particle_sys.draw(back_dc);
    on_draw(back_dc);
    
    // 2. 一次性复制到屏幕
    HDC hdc = GetDC(hwnd);
    BitBlt(hdc, 0, 0, screen_width, screen_height, back_dc, 0, 0, SRCCOPY);
    ReleaseDC(hwnd, hdc);
}
```

**为什么能避免闪烁**：
- 屏幕刷新是周期性的
- 如果在刷新期间部分内容已更新而部分未更新，就会闪烁
- 双缓冲确保整个帧一次性显示

#### 2. 高精度定时器

**问题**：Windows 的 `Sleep()` 和 `GetTickCount()` 精度不够（约 10-15ms）

**解决方案**：使用 `QueryPerformanceCounter`

**实现**：
```cpp
// 初始化
LARGE_INTEGER freq, last_time;
QueryPerformanceFrequency(&freq); // 获取计数器频率
QueryPerformanceCounter(&last_time); // 获取初始时间

// 每帧计算
LARGE_INTEGER now;
QueryPerformanceCounter(&now);
delta_time = (float)(now.QuadPart - last_time.QuadPart) / freq.QuadPart;
last_time = now;
```

**精度**：
- 取决于硬件，但通常在微秒级
- 足够用于游戏的帧率控制

**最大帧间隔限制**：
```cpp
if (delta_time > 0.033f) delta_time = 0.033f;
```

**为什么需要限制**：
- 如果游戏卡顿或调试断点暂停，`delta_time` 会非常大
- 这会导致物理模拟和动画出现跳跃
- 限制为 0.033 秒（约 30 FPS）确保即使卡顿也不会出现异常行为

#### 3. 物理模拟（简化版）

**核心思想**：数值积分

**欧拉积分**：
```cpp
// 位置更新
position += velocity * dt;

// 速度更新
velocity += acceleration * dt;
```

**物理世界更新**：
```cpp
void update(float dt) {
    for (auto* body : bodies) {
        if (!body->active) continue;
        
        // 1. 应用重力
        if (body->physics.use_gravity) {
            body->physics.acceleration += gravity;
        }
        
        // 2. 更新速度
        body->physics.velocity += body->physics.acceleration * dt;
        
        // 3. 应用摩擦力
        if (body->physics.friction > 0 && body->physics.velocity.length() > 0) {
            // 摩擦力方向与速度方向相反
            vec2 friction_force = body->physics.velocity.normalized() * 
                                   (-body->physics.friction * body->physics.mass);
            body->physics.velocity += friction_force / body->physics.mass * dt;
        }
        
        // 4. 更新位置
        body->position += body->physics.velocity * dt;
        
        // 5. 重置加速度（力是瞬时的）
        body->physics.acceleration = vec2(0, 0);
    }
}
```

**力与冲量**：
```cpp
// 力（持续，需要多帧应用）
void apply_force(game_object* obj, const vec2& force) {
    if (obj->physics.body_type == physics_body::DYNAMIC) {
        obj->physics.acceleration += force / obj->physics.mass; // F = ma
    }
}

// 冲量（瞬时，直接改变速度）
void apply_impulse(game_object* obj, const vec2& impulse) {
    if (obj->physics.body_type == physics_body::DYNAMIC) {
        obj->physics.velocity += impulse / obj->physics.mass; // Δv = J/m
    }
}
```

**物理体类型**：
- `STATIC`：静态，不移动（如地板、墙壁）
- `DYNAMIC`：动态，受物理影响（如玩家、可移动物体）
- `KINEMATIC`：运动学，通过代码控制移动，不受物理影响（如移动平台）

**注意**：当前实现中 `STATIC` 和 `KINEMATIC` 的处理不完整，需要额外的碰撞检测和响应

#### 4. 粒子系统

**粒子发射**：
```cpp
void emit(const vec2& pos, int count, const color& start_c, const color& end_c,
          float min_speed = 50, float max_speed = 300, 
          float min_life = 0.5f, float max_life = 2.0f) {
    
    std::uniform_real_distribution<float> angle_dist(0, 2 * 3.14159f); // 0-360度
    std::uniform_real_distribution<float> speed_dist(min_speed, max_speed);
    std::uniform_real_distribution<float> life_dist(min_life, max_life);
    
    for (int i = 0; i < count; i++) {
        particle p;
        float angle = angle_dist(rng);
        float speed = speed_dist(rng);
        float lifetime = life_dist(rng);
        
        // 初始化粒子
        p.init(pos, 
               vec2(cos(angle) * speed, sin(angle) * speed), // 随机方向
               start_c, end_c,
               lifetime, 
               4, 0); // 大小从 4 变到 0
        particles.push_back(p);
    }
}
```

**粒子更新**：
```cpp
bool update(float dt) {
    if (!active) return false;
    
    // 减少生命周期
    life -= dt;
    if (life <= 0) { active = false; return false; }
    
    // 物理更新
    velocity += acceleration * dt;
    position += velocity * dt;
    return true;
}
```

**粒子绘制**：
```cpp
void draw(HDC hdc) {
    if (!active) return;
    
    // 计算插值参数
    float t = 1.0f - (life / max_life); // 0 到 1
    
    // 颜色插值
    color c = start_color.lerp(end_color, t);
    
    // 大小插值
    float sz = start_size + (end_size - start_size) * t;
    
    // 绘制矩形
    RECT r = {(int)(position.x - sz/2), (int)(position.y - sz/2),
              (int)(position.x + sz/2), (int)(position.y + sz/2)};
    HBRUSH brush = CreateSolidBrush(c.to_rgb());
    FillRect(hdc, &r, brush);
    DeleteObject(brush);
}
```

**颜色插值算法**：
```cpp
color lerp(const color& other, float t) const {
    return color(r + (other.r - r) * t, 
                 g + (other.g - g) * t,
                 b + (other.b - b) * t, 
                 a + (other.a - a) * t);
}
```

#### 5. 摄像机跟随

**平滑跟随算法**：
```cpp
void update(float dt) {
    if (target) {
        vec2 target_pos = target->position;
        // 线性插值：当前位置 += (目标位置 - 当前位置) × 平滑系数
        position.x += (target_pos.x - position.x) * smooth_speed;
        position.y += (target_pos.y - position.y) * smooth_speed;
    }
}
```

**为什么使用插值**：
- 直接设置 `position = target_pos` 会导致摄像机"跳"到目标位置
- 插值使移动更平滑、更自然
- `smooth_speed` 控制跟随速度：
  - 值越小，跟随越慢、越平滑
  - 值越大，跟随越快、越"紧"

**坐标转换**：
```cpp
vec2 world_to_screen(const vec2& world_pos) const {
    vec2 result(
        (world_pos.x - position.x) * zoom + viewport.w/2,
        (world_pos.y - position.y) * zoom + viewport.h/2
    );
    // 如果有震动，添加随机偏移
    if (shake_intensity > 0) {
        result.x += (rand() % (int)(shake_intensity * 2 + 1)) - shake_intensity;
        result.y += (rand() % (int)(shake_intensity * 2 + 1)) - shake_intensity;
    }
    return result;
}
```

**转换原理**：
1. 相对于摄像机位置：`world_pos - position`
2. 应用缩放：`× zoom`
3. 移到视口中心：`+ viewport.w/2, + viewport.h/2`

#### 6. 输入状态检测

**"刚按下"检测**：
```cpp
bool get_key_down(int key) const {
    return key >= 0 && key < 256 && keys[key] && !prev_keys[key];
}
```

**为什么需要两帧状态**：
- `keys[key]`：当前帧是否按下
- `prev_keys[key]`：上一帧是否按下

**检测逻辑**：
| 当前 | 上一帧 | 结果 | 含义 |
|------|--------|------|------|
| false | false | false | 未按下 |
| false | true | false | 刚释放（可用于 `get_key_up`） |
| true | false | true | 刚按下（`get_key_down`） |
| true | true | false | 持续按下（但不是"刚"按下） |

**应用场景**：
- `is_key_pressed()`：持续检测（如移动、射击蓄力）
- `is_key_just_pressed()`：单次检测（如跳跃、菜单选择）

#### 7. 场景延迟切换

**问题**：如果在更新过程中直接切换场景，可能导致：
- 当前帧的更新不完整
- 迭代器失效（正在遍历场景对象时切换）
- 生命周期回调顺序混乱

**解决方案**：延迟切换

**实现**：
```cpp
class engine {
private:
    scene* current_scene = nullptr;
    scene* next_scene = nullptr;
    
public:
    void switch_scene(const std::string& name) {
        for (auto* s : scenes) {
            if (s->get_name() == name) {
                next_scene = s; // 只设置指针，不立即切换
                break;
            }
        }
    }
    
    void update_scene() {
        // 在下一帧的更新开始时切换
        if (next_scene && next_scene != current_scene) {
            if (current_scene) current_scene->on_exit();
            current_scene = next_scene;
            if (current_scene) current_scene->on_enter();
            next_scene = nullptr;
        }
        if (current_scene) current_scene->update(delta_time);
    }
};
```

**生命周期回调顺序**：
1. 旧场景 `on_exit()`
2. 新场景 `on_enter()`
3. 新场景 `update()`
4. 新场景 `draw()`

#### 8. 对象延迟添加/删除

**问题**：在遍历对象列表时添加或删除对象会导致：
- 迭代器失效
- 访问已删除对象
- 新添加的对象在同一帧立即更新（可能不是期望的行为）

**解决方案**：使用待处理列表

**实现**：
```cpp
class scene {
private:
    std::vector<game_object*> objects;
    std::vector<game_object*> pending_add;
    std::vector<game_object*> pending_remove;
    
public:
    void add_object(game_object* obj) {
        pending_add.push_back(obj); // 加入待添加列表
        obj->current_scene = this;
    }
    
    void remove_object(game_object* obj) {
        pending_remove.push_back(obj); // 加入待删除列表
    }
    
    void update(float dt) {
        // 1. 处理待添加
        for (auto* obj : pending_add) objects.push_back(obj);
        pending_add.clear();
        
        // 2. 处理待删除
        for (auto* obj : pending_remove) {
            auto it = std::find(objects.begin(), objects.end(), obj);
            if (it != objects.end()) {
                objects.erase(it);
                delete obj;
            }
        }
        pending_remove.clear();
        
        // 3. 更新所有对象
        for (auto* obj : objects) {
            if (obj->active) obj->update(dt);
        }
        
        on_update(dt);
    }
};
```

**优点**：
- 避免迭代器失效
- 确保添加的对象在下一帧才开始更新
- 确保删除的对象在当前帧完成更新后才被销毁

#### 9. 纹理加载（BMP 格式）

**BMP 文件结构**：
1. BITMAPFILEHEADER（14 字节）
   - `bfType`：文件类型，必须为 0x4D42 ("BM")
   - `bfSize`：文件大小
   - `bfOffBits`：像素数据偏移
2. BITMAPINFOHEADER（40 字节）
   - `biWidth`：宽度
   - `biHeight`：高度（正值表示 bottom-up，负值表示 top-down）
   - `biBitCount`：每像素位数（1, 4, 8, 16, 24, 32）
   - `biCompression`：压缩方式

**实现**：
```cpp
bool load_bmp(const char* filename) {
    FILE* f = fopen(filename, "rb");
    if (!f) return false;
    
    BITMAPFILEHEADER fh;
    BITMAPINFOHEADER ih;
    fread(&fh, sizeof(BITMAPFILEHEADER), 1, f);
    fread(&ih, sizeof(BITMAPINFOHEADER), 1, f);
    
    // 验证文件类型
    if (fh.bfType != 0x4D42) { fclose(f); return false; }
    
    width = ih.biWidth;
    height = abs(ih.biHeight); // 高度可能为负（top-down）
    
    // 分配像素数组
    delete[] pixels;
    pixels = new COLORREF[width * height];
    
    // 定位到像素数据
    fseek(f, fh.bfOffBits, SEEK_SET);
    
    // 24 位 BGR 格式
    if (ih.biBitCount == 24) {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                BYTE rgb[3]; // B, G, R
                fread(rgb, 1, 3, f);
                // 转换为 COLORREF（RGB 顺序）
                pixels[y * width + x] = RGB(rgb[2], rgb[1], rgb[0]);
            }
            // 行对齐：每行必须是 4 字节的倍数
            int padding = (4 - (width * 3) % 4) % 4;
            fseek(f, padding, SEEK_CUR);
        }
    }
    // 32 位 BGRA 格式
    else if (ih.biBitCount == 32) {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                BYTE rgba[4]; // B, G, R, A
                fread(rgba, 1, 4, f);
                pixels[y * width + x] = RGB(rgba[2], rgba[1], rgba[0]);
                if (rgba[3] < 255) has_alpha = true;
            }
        }
    }
    
    fclose(f);
    return true;
}
```

**注意点**：
- BMP 像素顺序是 BGR，不是 RGB
- BMP 行顺序是 bottom-up（从下到上），除非高度为负
- 每行必须是 4 字节对齐，需要处理 padding

#### 10. 颜色插值

**线性插值（Lerp）**：
```cpp
color lerp(const color& other, float t) const {
    return color(
        r + (other.r - r) * t,  // R = R1 + (R2 - R1) × t
        g + (other.g - g) * t,  // G = G1 + (G2 - G1) × t
        b + (other.b - b) * t,  // B = B1 + (B2 - B1) × t
        a + (other.a - a) * t   // A = A1 + (A2 - A1) × t
    );
}
```

**t 参数含义**：
- t = 0 → 返回当前颜色
- t = 0.5 → 返回两种颜色的中间色
- t = 1 → 返回目标颜色

**应用场景**：
- 粒子颜色渐变
- 淡入淡出效果
- 颜色过渡动画

## 总结

Creatworld 引擎采用了经典的游戏引擎架构，通过精心设计的模块划分和简洁的 API，实现了一个功能完整但代码量极小的 2D 游戏引擎。

### 架构特点

1. **单头文件设计**：整个引擎在一个 `.hpp` 文件中，易于集成
2. **零第三方依赖**：只使用 Windows 自带的 API
3. **面向对象设计**：使用类和继承组织代码
4. **组件化**：游戏对象包含物理、动画等组件
5. **场景-对象层次**：场景管理对象，对象是游戏中的实体

### 核心设计模式

1. **模板方法模式**：`engine`、`scene`、`game_object` 的虚函数（`on_start`, `on_update`, `on_draw` 等）
2. **组合模式**：`scene` 包含多个 `game_object`
3. **状态模式**：`animator` 管理多个动画状态
4. **观察者模式**：定时器回调函数
5. **工厂模式**：资源管理器创建纹理和声音

### 性能优化

1. **双缓冲渲染**：避免屏幕闪烁
2. **高精度计时**：平滑的帧率控制
3. **延迟操作**：场景切换、对象添加/删除延迟处理
4. **资源缓存**：纹理和音频缓存避免重复加载

### 学习价值

Creatworld 引擎是学习游戏引擎开发的绝佳材料，因为：

1. **代码量小**：约 1300 行，易于完整理解
2. **功能完整**：包含了游戏引擎的核心子系统
3. **无依赖**：不需要学习额外的库
4. **Windows 原生**：直接使用 Windows API，了解底层原理

对于想要了解游戏引擎工作原理的开发者，Creatworld 提供了一个简洁但完整的参考实现。
