/**
 * 控制面板模块
 * 负责控制开关的交互和MQTT命令发送
 */

class ControlPanel {
    constructor() {
        this.switches = {};
        this.commandLogs = {
            level1: [],
            level2: [],
            level3: []
        };
        this.maxLogEntries = 50;
        
        this.init();
    }

    init() {
        this.setupSwitches();
        this.setupControlButtons();
        console.log('✓ 控制面板已初始化');
    }
    
    /**
     * 设置所有控制开关
     */
    setupSwitches() {
        // 获取所有开关元素
        const switchElements = document.querySelectorAll('.toggle-switch input[type="checkbox"]');
        
        switchElements.forEach(switchElem => {
            const command = switchElem.dataset.command;
            if (command) {
                this.switches[command] = {
                    element: switchElem,
                    state: false
                };
                
                // 添加change事件监听
                switchElem.addEventListener('change', (e) => {
                    this.handleSwitchChange(command, e.target.checked);
                });
            }
        });
        
        console.log(`✓ 已设置 ${Object.keys(this.switches).length} 个控制开关`);
    }
    
    /**
     * 设置控制按钮
     */
    setupControlButtons() {
        const controlButtons = document.querySelectorAll('.control-btn');
        
        controlButtons.forEach(button => {
            button.addEventListener('click', (e) => {
                const action = e.target.dataset.action;
                this.handleButtonClick(action, e.target);
            });
        });
        
        console.log(`✓ 已设置 ${controlButtons.length} 个控制按钮`);
    }
    
    /**
     * 处理开关变化
     */
    handleSwitchChange(command, isChecked) {
        console.log(`开关变化: ${command} = ${isChecked}`);
        
        // 更新内部状态
        if (this.switches[command]) {
            this.switches[command].state = isChecked;
        }
        
        // 发送MQTT命令
        this.sendControlCommand(command, isChecked);
        
        // 添加到命令日志
        const level = this.getCommandLevel(command);
        const statusText = this.getCommandStatusText(command, isChecked);
        this.addCommandLog(level, statusText);
    }
    
    /**
     * 处理按钮点击
     */
    handleButtonClick(action, buttonElement) {
        console.log(`按钮点击: ${action}`);
        
        // 按钮点击效果
        buttonElement.classList.add('btn-clicked');
        setTimeout(() => {
            buttonElement.classList.remove('btn-clicked');
        }, 200);
        
        // 根据action触发相应的开关
        const commandMap = {
            'alarm-light-1': 'open_alarm_light',
            'upload-alarm': 'upload_alarm',
            'close-ventilation': 'close_ventilation',
            'close-pipeline': 'close_pipeline',
            'alarm': 'open_secondary_alarm',
            'fire-extinguisher': 'open_fire_extinguisher',
            'alarm-sound': 'open_tertiary_alarm',
            'alarm-light-3': 'open_tertiary_light',
            'alarm-vibration': 'open_alarm_vibration',
            'enhance-extinguisher': 'increase_fire_extinguisher'
        };
        
        const command = commandMap[action];
        if (command && this.switches[command]) {
            // 切换开关状态
            const newState = !this.switches[command].state;
            this.switches[command].element.checked = newState;
            this.handleSwitchChange(command, newState);
        }
    }

    /**
     * MQTT命令映射表
     * 所有命令统一使用 home/control/command 主题
     */
    getMQTTCommandMapping() {
        return {
            // 一级响应命令
            'open_alarm_light': {
                topic: 'home/control/command',
                command: 'open_alarm_light',
                description: '打开警报灯开关'
            },
            'upload_alarm': {
                topic: 'home/control/command',
                command: 'upload_alarm',
                description: '上传警报信息到服务器'
            },
            
            // 二级响应命令
            'close_ventilation': {
                topic: 'home/control/command',
                command: 'close_ventilation',
                description: '关闭通风系统'
            },
            'close_pipeline': {
                topic: 'home/control/command',
                command: 'close_pipeline',
                description: '关闭输送管道'
            },
            'open_secondary_alarm': {
                topic: 'home/control/command',
                command: 'open_secondary_alarm',
                description: '开启二级警报'
            },
            'open_fire_extinguisher': {
                topic: 'home/control/command',
                command: 'open_fire_extinguisher',
                description: '开启灭火器'
            },
            
            // 三级响应命令
            'open_tertiary_alarm': {
                topic: 'home/control/command',
                command: 'open_tertiary_alarm',
                description: '开启三级警报器'
            },
            'open_tertiary_light': {
                topic: 'home/control/command',
                command: 'open_tertiary_light',
                description: '开启三级警报灯'
            },
            'open_alarm_vibration': {
                topic: 'home/control/command',
                command: 'open_alarm_vibration',
                description: '开启警报震动'
            },
            'increase_fire_extinguisher': {
                topic: 'home/control/command',
                command: 'increase_fire_extinguisher',
                description: '加大灭火器功率'
            }
        };
    }

    /**
     * 发送控制命令到MQTT
     */
    sendControlCommand(command, value) {
        // 获取MQTT客户端
        const mqttClient = window.mqttClientManager;
        if (!mqttClient || !mqttClient.isConnected) {
            console.warn('MQTT未连接，无法发送命令');
            return;
        }
        
        // 获取命令映射
        const commandMapping = this.getMQTTCommandMapping();
        const mqttCommand = commandMapping[command];
        
        if (!mqttCommand) {
            console.error(`未找到命令映射: ${command}`);
            return;
        }
        
        // 构建MQTT消息
        const message = {
            command: mqttCommand.command,
            value: value ? 'ON' : 'OFF',
            timestamp: new Date().toISOString(),
            description: mqttCommand.description
        };
        
        // 发送到对应的主题
        console.log(`📤 发送MQTT命令到主题: ${mqttCommand.topic}`, message);
        mqttClient.publish(mqttCommand.topic, JSON.stringify(message));
        
        // 也发送到通用控制主题（兼容旧版本）
        mqttClient.sendControlCommand(command, value);
    }
    
    /**
     * 获取命令所属级别
     */
    getCommandLevel(command) {
        const level1Commands = ['open_alarm_light', 'upload_alarm'];
        const level2Commands = ['close_ventilation', 'close_pipeline', 'open_secondary_alarm', 'open_fire_extinguisher'];
        const level3Commands = ['open_tertiary_alarm', 'open_tertiary_light', 'open_alarm_vibration', 'increase_fire_extinguisher'];
        
        if (level1Commands.includes(command)) return 1;
        if (level2Commands.includes(command)) return 2;
        if (level3Commands.includes(command)) return 3;
        return 1;
    }
    
    /**
     * 获取命令状态文本
     */
    getCommandStatusText(command, value) {
        const statusMap = {
            open_alarm_light: value ? '警报灯已开启' : '警报灯已关闭',
            upload_alarm: value ? '警报已上传' : '警报上传已停止',
            close_ventilation: value ? '通风已关闭' : '通风已开启',
            close_pipeline: value ? '输送管道已关闭' : '输送管道已开启',
            open_secondary_alarm: value ? '二级响应报警已开启' : '二级响应报警已关闭',
            open_fire_extinguisher: value ? '灭火器已开启' : '灭火器已关闭',
            open_tertiary_alarm: value ? '三级报警器已开启' : '三级报警器已关闭',
            open_tertiary_light: value ? '三级报警灯已开启' : '三级报警灯已关闭',
            open_alarm_vibration: value ? '警报震动已开启' : '警报震动已关闭',
            increase_fire_extinguisher: value ? '灭火器已加大' : '灭火器已恢复正常'
        };
        
        return statusMap[command] || `${command}: ${value}`;
    }
    
    /**
     * 添加命令日志
     */
    addCommandLog(level, message) {
        const timestamp = new Date().toLocaleTimeString();
        const logMessage = `[${timestamp}] ${message}`;
        
        // 添加到对应级别的日志
        const levelKey = `level${level}`;
        this.commandLogs[levelKey].unshift(logMessage);
        
        // 限制日志条目数量
        if (this.commandLogs[levelKey].length > this.maxLogEntries) {
            this.commandLogs[levelKey] = this.commandLogs[levelKey].slice(0, this.maxLogEntries);
        }
        
        // 更新UI显示
        this.updateLogDisplay(level);
    }
    
    /**
     * 更新日志显示
     */
    updateLogDisplay(level) {
        const logElement = document.getElementById(`log-level-${level}`);
        if (!logElement) return;
        
        const levelKey = `level${level}`;
        const logs = this.commandLogs[levelKey];
        
        // 清空现有内容
        logElement.innerHTML = '';
        
        // 显示最近的10条日志
        logs.slice(0, 10).forEach(log => {
            const logEntry = document.createElement('div');
            logEntry.className = 'log-entry';
            logEntry.textContent = log;
            logElement.appendChild(logEntry);
        });
        
        // 如果没有日志，显示提示
        if (logs.length === 0) {
            logElement.innerHTML = '<div class="log-empty">暂无命令记录</div>';
        }
    }

    /**
     * 从MQTT更新开关状态
     */
    updateSwitchesFromMQTT(data) {
        console.log('🔄 [同步1] updateSwitchesFromMQTT 被调用');
        console.log('🔄 [同步1] 接收到的数据:', JSON.stringify(data));
        console.log('🔄 [同步1] this.switches 对象:', this.switches);
        
        Object.keys(data).forEach(key => {
            console.log(`🔄 [同步2] 处理命令: ${key}, 值: ${data[key]}`);
            
            if (this.switches[key]) {
                const value = data[key];
                console.log(`🔄 [同步3] 找到开关: ${key}`);
                console.log(`🔄 [同步3] 开关元素:`, this.switches[key].element);
                console.log(`🔄 [同步3] 开关当前状态:`, this.switches[key].state);
                console.log(`🔄 [同步3] 新值:`, value);
                
                // 更新开关UI
                this.switches[key].element.checked = value;
                this.switches[key].state = value;
                
                console.log(`🔄 [同步4] 开关已更新: ${key} = ${value}`);
                console.log(`🔄 [同步4] element.checked =`, this.switches[key].element.checked);
                
                // 添加日志（但不发送MQTT命令，避免循环）
                const level = this.getCommandLevel(key);
                const statusText = this.getCommandStatusText(key, value);
                this.addCommandLog(level, statusText + ' (来自MQTT)');
            } else {
                console.warn(`🔄 [同步2] ⚠️ 未找到开关: ${key}`);
                console.warn(`🔄 [同步2] 可用的开关:`, Object.keys(this.switches));
            }
        });
        
        console.log('🔄 [同步完成] updateSwitchesFromMQTT 执行结束');
    }

    /**
     * 重置所有开关
     */
    resetAllSwitches() {
        Object.keys(this.switches).forEach(command => {
            if (this.switches[command].element) {
                this.switches[command].element.checked = false;
                this.switches[command].state = false;
            }
        });
        
        // 发送重置命令
        Object.keys(this.switches).forEach(command => {
            this.sendControlCommand(command, false);
        });
        
        console.log('✓ 所有开关已重置');
    }
    
    /**
     * 清除指定级别的日志
     */
    clearLog(level) {
        const levelKey = `level${level}`;
        this.commandLogs[levelKey] = [];
        this.updateLogDisplay(level);
    }
    
    /**
     * 清除所有日志
     */
    clearAllLogs() {
        this.commandLogs.level1 = [];
        this.commandLogs.level2 = [];
        this.commandLogs.level3 = [];
        
        for (let i = 1; i <= 3; i++) {
            this.updateLogDisplay(i);
        }
        
        console.log('✓ 所有日志已清除');
    }
    
    /**
     * 激活一级警报
     */
    activateLevel1Alarm() {
        const level1Commands = ['open_alarm_light', 'upload_alarm'];
        
        level1Commands.forEach(command => {
            if (this.switches[command]) {
                this.switches[command].element.checked = true;
                this.handleSwitchChange(command, true);
            }
        });
        
        console.log('✓ 一级警报已激活');
    }
    
    /**
     * 激活二级警报
     */
    activateLevel2Alarm() {
        // 先激活一级
        this.activateLevel1Alarm();
        
        // 然后激活二级
        const level2Commands = ['close_ventilation', 'close_pipeline', 'open_secondary_alarm', 'open_fire_extinguisher'];
        
        level2Commands.forEach(command => {
            if (this.switches[command]) {
                this.switches[command].element.checked = true;
                this.handleSwitchChange(command, true);
            }
        });
        
        console.log('✓ 二级警报已激活');
    }
    
    /**
     * 激活三级警报
     */
    activateLevel3Alarm() {
        // 先激活一级和二级
        this.activateLevel2Alarm();
        
        // 然后激活三级
        const level3Commands = ['open_tertiary_alarm', 'open_tertiary_light', 'open_alarm_vibration', 'increase_fire_extinguisher'];
        
        level3Commands.forEach(command => {
            if (this.switches[command]) {
                this.switches[command].element.checked = true;
                this.handleSwitchChange(command, true);
            }
        });
        
        console.log('✓ 三级警报已激活');
    }
    
    /**
     * 获取所有开关状态
     */
    getAllSwitchStates() {
        const states = {};
        Object.keys(this.switches).forEach(command => {
            states[command] = this.switches[command].state;
        });
        return states;
    }
    
    /**
     * 获取所有日志
     */
    getAllLogs() {
        return {
            level1: [...this.commandLogs.level1],
            level2: [...this.commandLogs.level2],
            level3: [...this.commandLogs.level3]
        };
    }
}

// 创建全局控制面板实例
window.controlPanel = null;

// 页面加载完成后初始化
document.addEventListener('DOMContentLoaded', () => {
    window.controlPanel = new ControlPanel();
    console.log('控制面板已就绪');
});
