/**
 * 警报管理器模块
 * 负责处理警报弹窗显示和警报显示器更新
 */

class AlarmManager {
    constructor() {
        // 警报状态跟踪
        this.alarmStates = {
            'home/alarm/gas_leak': {
                active: false,           // 是否已激活
                lastTriggered: null,     // 最后触发时间
                cooldownTime: 300000,    // 冷却时间：5分钟（毫秒）
                displayIndex: 1,         // 显示在第一个警报显示器
                title: '气体泄漏警报',
                message: '检测到危险气体泄漏！',
                icon: '⚠️'
            },
            'home/alarm/temperature': {
                active: false,
                lastTriggered: null,
                cooldownTime: 300000,
                displayIndex: 2,         // 显示在第二个警报显示器
                title: '温度警报',
                message: '检测到温度异常！',
                icon: '🌡️'
            },
            'home/alarm/humidity': {
                active: false,
                lastTriggered: null,
                cooldownTime: 300000,
                displayIndex: 4,         // 显示在第四个警报显示器（实际是第三个，因为第3个是温度显示器）
                title: '湿度警报',
                message: '检测到湿度异常！',
                icon: '💧'
            },
            'home/alarm/smoke': {
                active: false,
                lastTriggered: null,
                cooldownTime: 300000,
                displayIndex: 2,         // 显示在第二个警报显示器
                title: '烟雾警报',
                message: '检测到烟雾！',
                icon: '🔥'
            }
        };
        
        // 当前显示的弹窗列表
        this.activePopups = [];
        
        // 自动恢复定时器
        this.autoRecoveryTimers = {};
        
        this.init();
    }
    
    /**
     * 初始化
     */
    init() {
        console.log('✓ 警报管理器已初始化');
        
        // 监听MQTT消息
        this.setupMQTTListener();
        
        // 创建弹窗容器
        this.createPopupContainer();
    }
    
    /**
     * 创建弹窗容器
     */
    createPopupContainer() {
        // 检查是否已存在
        if (document.getElementById('alarm-popup-container')) {
            return;
        }
        
        const container = document.createElement('div');
        container.id = 'alarm-popup-container';
        container.className = 'alarm-popup-container';
        document.body.appendChild(container);
    }
    
    /**
     * 设置MQTT监听器
     */
    setupMQTTListener() {
        // 等待MQTT客户端就绪
        const checkMQTT = setInterval(() => {
            if (window.mqttClientManager) {
                clearInterval(checkMQTT);
                
                // 注册消息回调
                window.mqttClientManager.on('onMessageReceived', (data) => {
                    this.handleMQTTMessage(data.topic, data.message);
                });
                
                console.log('✓ 警报管理器已连接到MQTT客户端');
            }
        }, 100);
    }
    
    /**
     * 处理MQTT消息
     */
    handleMQTTMessage(topic, message) {
        // 检查是否是警报主题
        if (!this.alarmStates[topic]) {
            return;
        }
        
        console.log(`🚨 收到警报消息 - 主题: ${topic}, 内容: ${message}`);
        
        // 特殊处理烟雾警报主题
        if (topic === 'home/alarm/smoke') {
            try {
                // 尝试解析JSON格式的消息
                const data = JSON.parse(message);
                
                if (data.smoke === 'detected') {
                    // 烟雾检测到，触发警报
                    console.log('🔥 检测到烟雾，触发警报');
                    this.triggerAlarm(topic, message);
                } else if (data.smoke === 'clean') {
                    // 烟雾已清除，恢复正常
                    console.log('✅ 烟雾已清除，恢复正常状态');
                    this.dismissAlarm(topic);
                }
            } catch (e) {
                // 非JSON格式，尝试直接检查字符串
                if (message.includes('detected')) {
                    console.log('🔥 检测到烟雾，触发警报');
                    this.triggerAlarm(topic, message);
                } else if (message.includes('clean')) {
                    console.log('✅ 烟雾已清除，恢复正常状态');
                    this.dismissAlarm(topic);
                }
            }
            return;
        }
        
        // 其他警报主题的默认处理
        this.triggerAlarm(topic, message);
    }
    
    /**
     * 触发警报
     * 说明：已移除冷却期限制，确认后可立即再次触发弹窗
     */
    triggerAlarm(topic, message) {
        const alarmState = this.alarmStates[topic];
        
        if (!alarmState) {
            console.warn(`未知的警报主题: ${topic}`);
            return;
        }
        
        console.log(`🔍 触发警报 - 主题: ${topic}, 当前状态: active=${alarmState.active}`);
        
        // 激活警报（不检查冷却期，允许立即重复触发）
        alarmState.active = true;
        alarmState.lastTriggered = Date.now();
        
        // 显示弹窗
        this.showAlarmPopup(topic, message);
        
        // 更新警报显示器
        this.updateAlarmDisplay(topic, true);
        
        // 设置自动恢复定时器（5分钟后）
        this.setAutoRecovery(topic);
        
        console.log(`🚨 警报已触发: ${alarmState.title}`);
    }
    
    /**
     * 显示警报弹窗
     */
    showAlarmPopup(topic, message) {
        const alarmState = this.alarmStates[topic];
        
        // 创建弹窗元素
        const popup = document.createElement('div');
        popup.className = 'alarm-popup show';
        popup.dataset.topic = topic;
        
        // 解析消息内容
        let displayMessage = alarmState.message;
        let alarmValue = '';
        
        try {
            const data = JSON.parse(message);
            if (data.value !== undefined) {
                alarmValue = ` (当前值: ${data.value})`;
            }
            if (data.message) {
                displayMessage = data.message;
            }
        } catch (e) {
            // 非JSON格式，使用原始消息
            alarmValue = `: ${message}`;
        }
        
        popup.innerHTML = `
            <div class="alarm-popup-header">
                <span class="alarm-icon">${alarmState.icon}</span>
                <h3 class="alarm-title">${alarmState.title}</h3>
                <button class="alarm-close-btn" onclick="alarmManager.closePopup('${topic}')">&times;</button>
            </div>
            <div class="alarm-popup-body">
                <p class="alarm-message">${displayMessage}${alarmValue}</p>
                <p class="alarm-time">触发时间: ${new Date().toLocaleString()}</p>
            </div>
            <div class="alarm-popup-footer">
                <button class="alarm-action-btn confirm-btn" onclick="alarmManager.confirmAlarm('${topic}')">确认</button>
                <button class="alarm-action-btn dismiss-btn" onclick="alarmManager.dismissAlarm('${topic}')">忽略</button>
            </div>
        `;
        
        // 添加到容器
        const container = document.getElementById('alarm-popup-container');
        container.appendChild(popup);
        
        // 添加到活动弹窗列表
        this.activePopups.push({
            topic: topic,
            element: popup,
            timestamp: Date.now()
        });
        
        // 播放警报声音（可选）
        this.playAlarmSound();
        
        // 触发浏览器通知（如果已授权）
        this.showBrowserNotification(alarmState.title, displayMessage + alarmValue);
    }
    
    /**
     * 关闭弹窗
     */
    closePopup(topic) {
        const popupIndex = this.activePopups.findIndex(p => p.topic === topic);
        
        if (popupIndex === -1) {
            return;
        }
        
        const popup = this.activePopups[popupIndex];
        
        // 添加关闭动画
        popup.element.classList.remove('show');
        popup.element.classList.add('hide');
        
        // 动画结束后移除元素
        setTimeout(() => {
            if (popup.element.parentNode) {
                popup.element.parentNode.removeChild(popup.element);
            }
        }, 300);
        
        // 从列表中移除
        this.activePopups.splice(popupIndex, 1);
        
        console.log(`关闭警报弹窗: ${topic}`);
    }
    
    /**
     * 确认警报
     */
    confirmAlarm(topic) {
        console.log(`📝 确认警报: ${topic}`);
        
        // 关闭弹窗
        this.closePopup(topic);
        
        // 立即重置警报状态，允许再次触发弹窗
        const alarmState = this.alarmStates[topic];
        if (alarmState) {
            console.log(`   🔄 重置前状态 - active: ${alarmState.active}, lastTriggered: ${alarmState.lastTriggered}`);
            
            alarmState.active = false;
            alarmState.lastTriggered = null;
            
            console.log(`   ✅ 重置后状态 - active: ${alarmState.active}, lastTriggered: ${alarmState.lastTriggered}`);
        }
        
        // 清除自动恢复定时器
        if (this.autoRecoveryTimers[topic]) {
            clearTimeout(this.autoRecoveryTimers[topic]);
            delete this.autoRecoveryTimers[topic];
            console.log(`   🗑️ 已清除自动恢复定时器`);
        }
        
        // 注意：保持警报显示器的警报状态，不恢复为正常状态
        // 这样用户可以看到警报仍然存在，但弹窗已确认
        // 如果希望显示器也恢复正常，取消下面这行的注释：
        // this.updateAlarmDisplay(topic, false);
        
        console.log(`✓ 警报弹窗已确认并关闭: ${topic}，下次再收到相同警报时会重新弹窗`);
    }
    
    /**
     * 忽略警报
     */
    dismissAlarm(topic) {
        console.log(`忽略警报: ${topic}`);
        
        // 关闭弹窗
        this.closePopup(topic);
        
        // 重置警报状态（允许立即再次触发）
        const alarmState = this.alarmStates[topic];
        if (alarmState) {
            alarmState.active = false;
            alarmState.lastTriggered = null;
        }
        
        // 清除自动恢复定时器
        if (this.autoRecoveryTimers[topic]) {
            clearTimeout(this.autoRecoveryTimers[topic]);
            delete this.autoRecoveryTimers[topic];
        }
        
        // 更新警报显示器（恢复正常状态）
        this.updateAlarmDisplay(topic, false);
    }
    
    /**
     * 设置自动恢复
     */
    setAutoRecovery(topic) {
        // 清除旧的定时器
        if (this.autoRecoveryTimers[topic]) {
            clearTimeout(this.autoRecoveryTimers[topic]);
        }
        
        const alarmState = this.alarmStates[topic];
        
        // 5分钟后自动恢复
        this.autoRecoveryTimers[topic] = setTimeout(() => {
            console.log(`自动恢复警报状态: ${topic}`);
            
            // 关闭弹窗（如果还在显示）
            this.closePopup(topic);
            
            // 重置警报状态
            alarmState.active = false;
            alarmState.lastTriggered = null;
            
            // 更新警报显示器
            this.updateAlarmDisplay(topic, false);
            
            delete this.autoRecoveryTimers[topic];
        }, alarmState.cooldownTime);
    }
    
    /**
     * 更新警报显示器
     */
    updateAlarmDisplay(topic, isAlarm) {
        const alarmState = this.alarmStates[topic];
        
        if (!alarmState) {
            return;
        }
        
        // 根据displayIndex找到对应的显示器
        // displayIndex: 1=第一个警报显示器, 2=第二个警报显示器, 4=第三个警报显示器
        let displayElement;
        
        if (alarmState.displayIndex === 1) {
            displayElement = document.getElementById('alarm-display-1');
        } else if (alarmState.displayIndex === 2) {
            displayElement = document.getElementById('alarm-display-2');
        } else if (alarmState.displayIndex === 4) {
            displayElement = document.getElementById('alarm-display-3');
        }
        
        if (!displayElement) {
            console.warn(`未找到警报显示器: displayIndex=${alarmState.displayIndex}`);
            return;
        }
        
        const statusIndicator = displayElement.querySelector('.status-indicator');
        const statusText = displayElement.querySelector('.status-text');
        
        if (isAlarm) {
            // 显示警报状态
            displayElement.classList.add('alarm-active');
            displayElement.classList.remove('normal');
            
            if (statusIndicator) {
                statusIndicator.style.backgroundColor = '#dc2626';
                statusIndicator.classList.add('pulse');
            }
            
            if (statusText) {
                statusText.textContent = alarmState.title;
                statusText.style.color = '#dc2626';
            }
        } else {
            // 恢复正常状态
            displayElement.classList.remove('alarm-active');
            displayElement.classList.add('normal');
            
            if (statusIndicator) {
                statusIndicator.style.backgroundColor = '#38a169';
                statusIndicator.classList.remove('pulse');
            }
            
            if (statusText) {
                statusText.textContent = '系统正常';
                statusText.style.color = '#38a169';
            }
        }
        
        console.log(`更新警报显示器 ${alarmState.displayIndex}: ${isAlarm ? '警报' : '正常'}`);
    }
    
    /**
     * 播放警报声音
     */
    playAlarmSound() {
        // 创建简单的警报音效
        try {
            const audioContext = new (window.AudioContext || window.webkitAudioContext)();
            const oscillator = audioContext.createOscillator();
            const gainNode = audioContext.createGain();
            
            oscillator.connect(gainNode);
            gainNode.connect(audioContext.destination);
            
            oscillator.frequency.value = 800;
            oscillator.type = 'sine';
            
            gainNode.gain.setValueAtTime(0.3, audioContext.currentTime);
            gainNode.gain.exponentialRampToValueAtTime(0.01, audioContext.currentTime + 0.5);
            
            oscillator.start(audioContext.currentTime);
            oscillator.stop(audioContext.currentTime + 0.5);
        } catch (e) {
            console.warn('无法播放警报声音:', e);
        }
    }
    
    /**
     * 显示浏览器通知
     */
    showBrowserNotification(title, message) {
        // 检查是否支持通知
        if (!('Notification' in window)) {
            return;
        }
        
        // 检查权限
        if (Notification.permission === 'granted') {
            new Notification(title, {
                body: message,
                icon: '🚨',
                badge: '⚠️',
                requireInteraction: true
            });
        } else if (Notification.permission !== 'denied') {
            // 请求权限
            Notification.requestPermission().then(permission => {
                if (permission === 'granted') {
                    new Notification(title, {
                        body: message,
                        icon: '🚨',
                        badge: '⚠️',
                        requireInteraction: true
                    });
                }
            });
        }
    }
    
    /**
     * 获取所有警报状态
     */
    getAllAlarmStates() {
        const states = {};
        
        for (const topic in this.alarmStates) {
            const state = this.alarmStates[topic];
            states[topic] = {
                active: state.active,
                lastTriggered: state.lastTriggered,
                title: state.title
            };
        }
        
        return states;
    }
    
    /**
     * 重置所有警报
     */
    resetAllAlarms() {
        console.log('重置所有警报');
        
        // 关闭所有弹窗
        [...this.activePopups].forEach(popup => {
            this.closePopup(popup.topic);
        });
        
        // 清除所有定时器
        for (const topic in this.autoRecoveryTimers) {
            clearTimeout(this.autoRecoveryTimers[topic]);
        }
        this.autoRecoveryTimers = {};
        
        // 重置所有状态
        for (const topic in this.alarmStates) {
            this.alarmStates[topic].active = false;
            this.alarmStates[topic].lastTriggered = null;
            this.updateAlarmDisplay(topic, false);
        }
        
        console.log('✓ 所有警报已重置');
    }
    
    /**
     * 手动触发测试警报
     */
    testAlarm(topic) {
        if (!this.alarmStates[topic]) {
            console.error(`未知的警报主题: ${topic}`);
            return;
        }
        
        console.log(`测试警报: ${topic}`);
        
        // 临时重置状态以允许测试
        this.alarmStates[topic].active = false;
        this.alarmStates[topic].lastTriggered = null;
        
        // 触发警报
        this.triggerAlarm(topic, JSON.stringify({ value: '测试', message: '这是一个测试警报' }));
    }
}

// 创建全局警报管理器实例
window.alarmManager = null;

// 页面加载完成后初始化
document.addEventListener('DOMContentLoaded', () => {
    window.alarmManager = new AlarmManager();
    console.log('警报管理器已就绪');
});

