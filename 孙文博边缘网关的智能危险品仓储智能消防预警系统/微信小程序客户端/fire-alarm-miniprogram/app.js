// app.js - 智能消防预警系统小程序全局逻辑

const mqttManager = require('./utils/mqttManager.js');
const mqttConfig = require('./utils/mqttConfig.js');

App({
  globalData: {
    // MQTT配置
    mqttConfig: mqttConfig.server,
    
    // MQTT管理器实例
    mqttManager: null,
    mqttConnected: false,
    mqttStatus: '未连接',
    
    // 系统状态（合理的初始值，避免触发异常警报）
    systemStatus: {
      isOnline: false,
      alarmLevel: 0,
      temperature: 25.0,    // 室温默认值
      humidity: 50.0,       // 舒适湿度默认值
      pressure: 101.3,      // 标准大气压
      smoke: 0,
      gas: 0,
      tvoc: 0              // TVOC初始值，等待MQTT数据
    },
    
    // ✅ TVOC告警配置（全局）
    tvocAlarmThreshold: 70,  // TVOC告警阈值（/50mg/m³）
    tvocAlarmTriggered: false,  // 告警状态标志（避免重复弹窗）
    
    // 🚨 警报防抖状态记录
    alarmDebounce: {
      // 记录每种警报类型的最后弹窗时间
      lastAlertTime: {},
      // 记录每种警报类型是否正在显示弹窗
      activeAlerts: {},
      // 防抖时间（毫秒）- 同一警报在此时间内不会重复弹窗
      debounceTime: 30000 // 默认 30 秒
    },
    
    // 控制状态（对应Qt项目的10个开关）
    controlStates: {
      // 一级响应
      level1: {
        alarmLight: false,        // open_alarm_light
        uploadAlarm: false        // upload_alarm
      },
      // 二级响应  
      level2: {
        closeVentilation: false,  // close_ventilation
        closePipeline: false,     // close_pipeline
        alarm: false,             // open_secondary_alarm
        fireExtinguisher: false   // open_fire_extinguisher
      },
      // 三级响应
      level3: {
        alarmSound: false,        // open_tertiary_alarm
        alarmLight: false,        // open_tertiary_light
        alarmVibration: false,    // open_alarm_vibration
        enhanceExtinguisher: false // increase_fire_extinguisher
      }
    },
    
    // MQTT消息历史
    messageHistory: [],
    maxHistorySize: 100,
    
    // 图表配置
    chartConfig: {
      isRunning: false,
      interval: 1000,
      maxDataPoints: 50,
      sensors: {
        temperature: { color: '#ff4444', style: 'solid', width: 2 },
        humidity: { color: '#44ff44', style: 'solid', width: 2 },
        pressure: { color: '#4444ff', style: 'solid', width: 2 }
      }
    }
  },

  onLaunch() {
    console.log('智能消防预警系统小程序启动');
    
    // 初始化MQTT管理器
    this.initMqtt();
    
    // 自动连接MQTT服务器
    this.autoConnectMqtt();
    
    // 检查小程序版本更新
    this.checkUpdate();
    
    // 初始化系统状态
    this.initSystemStatus();
    
    // 设置全局错误处理
    this.setupErrorHandler();
  },

  onShow() {
    console.log('小程序显示');
    // 可以在这里添加后台切回前台时的逻辑
  },

  onHide() {
    console.log('小程序隐藏');
    // 可以在这里添加切到后台时的逻辑
  },

  // 检查小程序更新
  checkUpdate() {
    const updateManager = wx.getUpdateManager();
    
    updateManager.onCheckForUpdate((res) => {
      console.log('检查更新结果:', res.hasUpdate);
    });

    updateManager.onUpdateReady(() => {
      wx.showModal({
        title: '更新提示',
        content: '新版本已经准备好，是否重启应用？',
        success: (res) => {
          if (res.confirm) {
            updateManager.applyUpdate();
          }
        }
      });
    });

    updateManager.onUpdateFailed(() => {
      wx.showToast({
        title: '更新失败',
        icon: 'error'
      });
    });
  },

  // 初始化系统状态
  initSystemStatus() {
    // 不再生成模拟数据，等待MQTT真实数据
    console.log('[App] 系统状态初始化完成，等待MQTT数据...');
  },

  // 设置全局错误处理
  setupErrorHandler() {
    wx.onError((error) => {
      console.error('小程序错误:', error);
      // 可以在这里上报错误日志
    });
  },

  // 更新系统状态
  updateSystemStatus(newStatus) {
    Object.assign(this.globalData.systemStatus, newStatus);
    
    // 通知所有页面状态更新
    this.notifyStatusUpdate(newStatus);
    
    // 检查警报条件
    this.checkAlarmConditions(newStatus);
  },

  // 通知状态更新
  notifyStatusUpdate(status) {
    const pages = getCurrentPages();
    pages.forEach(page => {
      if (page.onSystemStatusUpdate && typeof page.onSystemStatusUpdate === 'function') {
        page.onSystemStatusUpdate(status);
      }
    });
  },

  // 检查警报条件（已废弃，警报由MQTT消息触发）
  checkAlarmConditions(status) {
    // ✅ 警报检测已改为基于MQTT消息
    // 不再根据传感器数值自动判断警报
    // 所有警报由服务器发送到对应的MQTT主题：
    // - home/alarm/smoke (烟雾警报)
    // - home/alarm/gas (气体警报)
    // - home/alarm/tvoc (TVOC警报)
    console.log('[App] 警报检测已改为基于MQTT消息，不再自动判断');
  },

  // 触发警报
  triggerAlarm(level) {
    console.log(`触发 ${level} 级警报`);
    
    const alarmMessages = {
      0: '系统正常',
      1: '一级警报：检测到异常数值',
      2: '二级警报：系统存在风险', 
      3: '三级警报：紧急情况！'
    };
    
    if (level > 0) {
      // 设备震动提醒（根据警报级别设置震动强度）
      const vibrateTypes = ['light', 'medium', 'heavy'];
      wx.vibrateShort({
        type: vibrateTypes[level - 1] || 'heavy',
        success: () => {
          console.log(`[App] 警报震动提醒已触发（级别${level}）`);
        },
        fail: (err) => {
          console.error('[App] 警报震动提醒失败:', err);
        }
      });
      
      // 显示警报提示
      wx.showModal({
        title: '⚠️ 系统警报',
        content: alarmMessages[level],
        showCancel: level < 3,
        confirmText: '确认',
        cancelText: '忽略',
        confirmColor: level >= 2 ? '#ff4444' : '#07c160',
        success: (res) => {
          if (res.confirm) {
            // 自动跳转到控制页面
            wx.switchTab({
              url: '/pages/control/control'
            });
          }
        }
      });
    }
  },

  // 更新控制状态
  updateControlState(level, control, state) {
    if (this.globalData.controlStates[level]) {
      this.globalData.controlStates[level][control] = state;
      
      // 通知页面状态更新
      const pages = getCurrentPages();
      pages.forEach(page => {
        if (page.onControlStateUpdate && typeof page.onControlStateUpdate === 'function') {
          page.onControlStateUpdate(level, control, state);
        }
      });
      
      console.log(`控制状态更新: ${level}.${control} = ${state}`);
    }
  },

  // 获取当前系统状态
  getSystemStatus() {
    return { ...this.globalData.systemStatus };
  },

  // 获取当前控制状态
  getControlStates() {
    return { ...this.globalData.controlStates };
  },

  // 重置所有控制状态
  resetAllControls() {
    const resetState = {
      level1: { alarmLight: false, uploadAlarm: false },
      level2: { closeVentilation: false, closePipeline: false, alarm: false, fireExtinguisher: false },
      level3: { alarmSound: false, alarmLight: false, alarmVibration: false, enhanceExtinguisher: false }
    };
    
    this.globalData.controlStates = resetState;
    
    // 通知所有页面
    const pages = getCurrentPages();
    pages.forEach(page => {
      if (page.onControlReset && typeof page.onControlReset === 'function') {
        page.onControlReset();
      }
    });
    
    wx.showToast({
      title: '已重置所有控制',
      icon: 'success'
    });
  },

  // 模拟传感器数据
  generateSensorData() {
    const now = Date.now();
    const baseTemp = 25 + Math.sin(now * 0.0001) * 10;
    const baseHumidity = 50 + Math.cos(now * 0.00015) * 20; 
    const basePressure = 101 + Math.sin(now * 0.00005) * 5;
    
    const data = {
      timestamp: now,
      temperature: Math.max(0, Math.min(100, baseTemp + (Math.random() - 0.5) * 5)),
      humidity: Math.max(0, Math.min(100, baseHumidity + (Math.random() - 0.5) * 10)),
      pressure: Math.max(90, Math.min(120, basePressure + (Math.random() - 0.5) * 2))
    };
    
    // 格式化数值，保留1位小数
    data.temperature = parseFloat(data.temperature.toFixed(1));
    data.humidity = parseFloat(data.humidity.toFixed(1));
    data.pressure = parseFloat(data.pressure.toFixed(1));
    
    return data;
  },

  // ========== MQTT功能 ==========

  /**
   * 初始化MQTT管理器
   */
  initMqtt() {
    console.log('[App] 初始化MQTT管理器');
    
    // 保存MQTT管理器实例到全局数据
    this.globalData.mqttManager = mqttManager;
    
    // 注册消息处理器
    mqttManager.onMessage(this.handleMqttMessage.bind(this));
    
    // 注册状态处理器
    mqttManager.onStatus(this.handleMqttStatus.bind(this));
    
    console.log('[App] MQTT管理器初始化完成');
  },

  /**
   * 重新初始化MQTT管理器（用于配置更新）
   */
  initMqttManager() {
    console.log('[App] 重新初始化MQTT管理器，使用新配置');
    
    // 如果已经有连接，先断开
    const manager = this.globalData.mqttManager;
    const isConnected = manager && (manager.isConnectedMethod ? manager.isConnectedMethod() : manager.isConnected);
    if (manager && isConnected) {
      console.log('[App] 断开现有连接');
      manager.disconnect();
    }
    
    // 更新 mqttConfig 的服务器配置
    const currentConfig = this.globalData.mqttConfig;
    mqttConfig.server.host = currentConfig.server || currentConfig.host;
    mqttConfig.server.port = currentConfig.port;
    mqttConfig.server.username = currentConfig.username || '';
    mqttConfig.server.password = currentConfig.password || '';
    
    // 重新创建 mqttManager（注意：这需要 mqttManager 支持重新初始化）
    // 如果 mqttManager 是单例，我们需要更新其配置
    if (mqttManager.updateConfig) {
      mqttManager.updateConfig(mqttConfig.server);
    }
    
    // 重新注册处理器
    this.globalData.mqttManager = mqttManager;
    mqttManager.onMessage(this.handleMqttMessage.bind(this));
    mqttManager.onStatus(this.handleMqttStatus.bind(this));
    
    console.log('[App] MQTT管理器重新初始化完成:', {
      server: currentConfig.server || currentConfig.host,
      port: currentConfig.port
    });
  },

  /**
   * 自动连接MQTT服务器（小程序启动时调用）
   */
  autoConnectMqtt() {
    console.log('[App] 🚀 自动连接MQTT服务器...');
    
    // 显示连接中提示
    wx.showLoading({
      title: '连接MQTT...',
      mask: true
    });
    
    // 尝试连接
    this.connectMqtt()
      .then(() => {
        wx.hideLoading();
        console.log('[App] ✅ MQTT自动连接成功');
      })
      .catch(error => {
        wx.hideLoading();
        console.error('[App] ❌ MQTT自动连接失败:', error);
        
        // 震动提醒
        wx.vibrateShort({
          type: 'medium',
          success: () => {
            console.log('[App] MQTT连接失败震动提醒已触发');
          },
          fail: (err) => {
            console.error('[App] MQTT连接失败震动提醒失败:', err);
          }
        });
        
        // 弹窗提示用户手动连接
        wx.showModal({
          title: '⚠️ MQTT连接失败',
          content: '无法自动连接到MQTT服务器，请前往MQTT测试页面手动连接。',
          confirmText: '前往连接',
          cancelText: '稍后再说',
          confirmColor: '#ff9800',
          success: (res) => {
            if (res.confirm) {
              // 跳转到MQTT测试页面
              wx.navigateTo({
                url: '/pages/mqtt-test/mqtt-test',
                fail: (err) => {
                  console.error('[App] 跳转失败:', err);
                  wx.showToast({
                    title: '请从首页进入MQTT测试',
                    icon: 'none'
                  });
                }
              });
            }
          }
        });
      });
  },

  /**
   * 连接MQTT服务器
   * @param {object} options - 连接选项（可选）
   * @returns {Promise}
   */
  connectMqtt(options = {}) {
    console.log('[App] 开始连接MQTT服务器...');
    
    return mqttManager.connectWithMqttJs(options)
      .then(result => {
        console.log('[App] MQTT连接成功');
        this.globalData.mqttConnected = true;
        this.globalData.mqttStatus = '已连接';
        
        // 通知所有页面
        this.notifyMqttStatusUpdate('connected');
        
        return result;
      })
      .catch(error => {
        console.error('[App] MQTT连接失败:', error);
        this.globalData.mqttConnected = false;
        this.globalData.mqttStatus = '连接失败';
        
        // 通知所有页面
        this.notifyMqttStatusUpdate('error');
        
        throw error;
      });
  },

  /**
   * 断开MQTT连接
   */
  disconnectMqtt() {
    console.log('[App] 断开MQTT连接');
    mqttManager.disconnect();
    this.globalData.mqttConnected = false;
    this.globalData.mqttStatus = '已断开';
    this.notifyMqttStatusUpdate('disconnected');
  },

  /**
   * 处理MQTT消息
   * @param {string} topic - 消息主题
   * @param {string} message - 消息内容
   */
  handleMqttMessage(topic, message) {
    console.log('[App] 收到MQTT消息:', topic, message);
    
    // 使用 mqttConfig 解析消息
    const mqttConfig = require('./utils/mqttConfig.js');
    const parsed = mqttConfig.parseMessage(topic, message);
    
    console.log('[App] 解析后的消息:', parsed.type, parsed.topic);
    
    // 添加到消息历史
    this.addMessageToHistory(parsed);
    
    // 根据消息类型处理
    switch (parsed.type) {
      case 'sensor_data':
        this.handleSensorData(parsed.data);
        break;
        
      case 'control_command':
        this.handleControlCommand(parsed.data);
        break;
        
      case 'alarm':
        this.handleAlarm(parsed);
        break;
        
      case 'status':
        this.handleStatusMessage(parsed.data);
        break;
        
      default:
        console.log('[App] 未知消息类型:', parsed.type);
    }
    
    // 通知所有页面有新消息
    this.notifyMessageReceived(parsed);
  },

  /**
   * 处理MQTT状态变化
   * @param {object} data - 状态数据 { status, message }
   */
  handleMqttStatus(data) {
    const { status, message } = data;
    console.log('[App] MQTT状态:', status, message);
    
    this.globalData.mqttStatus = message;
    
    switch (status) {
      case 'connected':
        this.globalData.mqttConnected = true;
        wx.showToast({
          title: 'MQTT已连接',
          icon: 'success',
          duration: 2000
        });
        break;
        
      case 'disconnected':
        this.globalData.mqttConnected = false;
        break;
        
      case 'error':
        this.globalData.mqttConnected = false;
        wx.showToast({
          title: 'MQTT连接错误',
          icon: 'error',
          duration: 2000
        });
        break;
        
      case 'reconnecting':
        // 重连中...
        break;
    }
    
    this.notifyMqttStatusUpdate(status);
  },

  /**
   * 处理传感器数据
   * @param {object} data - 传感器数据
   */
  handleSensorData(data) {
    console.log('[App] 处理传感器数据:', data);
    
    // 键名映射：支持 temp/hum (stm32/web) 和 temperature/humidity (标准格式)
    const normalizedData = {
      temperature: data.temperature !== undefined ? data.temperature : 
                  (data.temp !== undefined ? data.temp : data.tem),
      humidity: data.humidity !== undefined ? data.humidity : data.hum,
      tvoc: data.tvoc !== undefined ? data.tvoc : data.TVOC,
      smoke: data.smoke,
      gas: data.gas
    };
    
    // 更新全局系统状态
    if (normalizedData.temperature !== undefined) {
      this.globalData.systemStatus.temperature = normalizedData.temperature;
    }
    if (normalizedData.humidity !== undefined) {
      this.globalData.systemStatus.humidity = normalizedData.humidity;
    }
    if (normalizedData.tvoc !== undefined) {
      this.globalData.systemStatus.tvoc = normalizedData.tvoc;
      // ✅ TVOC警报已改为基于MQTT消息，不再自动判断
    }
    if (normalizedData.smoke !== undefined) {
      this.globalData.systemStatus.smoke = normalizedData.smoke;
    }
    if (normalizedData.gas !== undefined) {
      this.globalData.systemStatus.gas = normalizedData.gas;
    }
    
    // 更新系统状态（触发警报检测）
    this.updateSystemStatus(this.globalData.systemStatus);
  },

  /**
   * 处理控制命令
   * @param {object} command - 控制命令
   */
  handleControlCommand(command) {
    console.log('[App] 处理控制命令:', command);
    
    // 更新控制状态
    const commandMap = {
      'open_alarm_light': { level: 'level1', key: 'alarmLight' },
      'upload_alarm': { level: 'level1', key: 'uploadAlarm' },
      'close_ventilation': { level: 'level2', key: 'closeVentilation' },
      'close_pipeline': { level: 'level2', key: 'closePipeline' },
      'open_secondary_alarm': { level: 'level2', key: 'alarm' },
      'open_fire_extinguisher': { level: 'level2', key: 'fireExtinguisher' },
      'open_tertiary_alarm': { level: 'level3', key: 'alarmSound' },
      'open_tertiary_light': { level: 'level3', key: 'alarmLight' },
      'open_alarm_vibration': { level: 'level3', key: 'alarmVibration' },
      'increase_fire_extinguisher': { level: 'level3', key: 'enhanceExtinguisher' }
    };
    
    for (let cmdKey in command) {
      const mapping = commandMap[cmdKey];
      if (mapping) {
        const value = command[cmdKey];
        this.updateControlState(mapping.level, mapping.key, value);
      }
    }
  },

  /**
   * 检查警报是否应该弹窗（防抖）
   * @param {string} alarmType - 警报类型
   * @returns {boolean} - 是否应该弹窗
   */
  shouldShowAlarm(alarmType) {
    const now = Date.now();
    const debounce = this.globalData.alarmDebounce;
    const lastTime = debounce.lastAlertTime[alarmType] || 0;
    const isActive = debounce.activeAlerts[alarmType] || false;
    
    // 如果弹窗仍在显示中，不重复弹
    if (isActive) {
      console.log(`[App] ⏸️ ${alarmType} 警报弹窗正在显示中，跳过`);
      return false;
    }
    
    // 如果距离上次弹窗时间小于防抖时间，不重复弹
    if (now - lastTime < debounce.debounceTime) {
      const remainingTime = Math.ceil((debounce.debounceTime - (now - lastTime)) / 1000);
      console.log(`[App] ⏸️ ${alarmType} 警报防抖中，还需 ${remainingTime} 秒后才能再次弹窗`);
      return false;
    }
    
    // 可以弹窗
    return true;
  },

  /**
   * 标记警报弹窗已显示
   * @param {string} alarmType - 警报类型
   */
  markAlarmShown(alarmType) {
    const debounce = this.globalData.alarmDebounce;
    debounce.lastAlertTime[alarmType] = Date.now();
    debounce.activeAlerts[alarmType] = true;
    console.log(`[App] ✅ ${alarmType} 警报弹窗已标记为显示中`);
  },

  /**
   * 标记警报弹窗已关闭
   * @param {string} alarmType - 警报类型
   */
  markAlarmClosed(alarmType) {
    const debounce = this.globalData.alarmDebounce;
    debounce.activeAlerts[alarmType] = false;
    // 🔥 清除最后弹窗时间，允许立即再次弹窗（无防抖限制）
    delete debounce.lastAlertTime[alarmType];
    console.log(`[App] ✅ ${alarmType} 警报弹窗已关闭，已清除防抖状态，可立即再次弹窗`);
  },

  /**
   * 重置所有警报防抖状态（调试用）
   */
  resetAlarmDebounce() {
    this.globalData.alarmDebounce.lastAlertTime = {};
    this.globalData.alarmDebounce.activeAlerts = {};
    console.log('[App] 🔄 所有警报防抖状态已重置');
  },

  /**
   * 处理警报消息
   * @param {object} parsed - 解析后的消息
   */
  handleAlarm(parsed) {
    console.log('[App] 处理警报:', parsed.subtype, parsed.data);
    
    // 警报信息配置
    const alarmConfig = {
      smoke_alarm: {
        title: '🚨 烟雾警报',
        icon: '🔥',
        color: '#ff0000',
        vibrate: 'long',
        redirectUrl: '/pages/control/control',
        showInMonitor: false, // 不在监控窗口显示
        alwaysAlert: false, // 需要检查 smoke 字段值
        valueKey: 'smoke' // 检查的键名
      },
      gas_alarm: {
        title: '⚠️ 气体警报',
        icon: '💨',
        color: '#ff6600',
        vibrate: 'heavy',
        redirectUrl: '/pages/monitor/monitor',
        showInMonitor: false, // 不在监控窗口显示
        alwaysAlert: false, // 需要检查 gas 字段值
        valueKey: 'gas' // 检查的键名
      },
      tvoc_alarm: {
        title: '⚠️ TVOC警报',
        icon: '🌫️',
        color: '#ff9800',
        vibrate: 'medium',
        redirectUrl: '/pages/monitor/monitor',
        showInMonitor: true, // 在监控窗口显示
        monitorKey: 'tvoc', // 监控窗口标识
        alwaysAlert: false, // 需要检查 tvoc 字段值
        valueKey: 'tvoc' // 检查的键名
      },
      gas_leak: {
        title: '⚠️ 气体泄漏警报',
        icon: '☠️',
        color: '#ff0000',
        vibrate: 'long',
        redirectUrl: '/pages/monitor/monitor',
        showInMonitor: false, // 不在监控窗口显示
        alwaysAlert: true // ✅ 收到消息就直接弹窗
      },
      temperature: {
        title: '🌡️ 温度警报',
        icon: '🔥',
        color: '#ff3300',
        vibrate: 'medium',
        redirectUrl: '/pages/monitor/monitor',
        showInMonitor: true, // 在监控窗口显示
        monitorKey: 'temperature', // 监控窗口标识
        alwaysAlert: true // ✅ 收到消息就直接弹窗
      },
      humidity: {
        title: '💧 湿度警报',
        icon: '💦',
        color: '#0099ff',
        vibrate: 'medium',
        redirectUrl: '/pages/monitor/monitor',
        showInMonitor: true, // 在监控窗口显示
        monitorKey: 'humidity', // 监控窗口标识
        alwaysAlert: true // ✅ 收到消息就直接弹窗
      }
    };
    
    const config = alarmConfig[parsed.subtype];
    if (!config) {
      console.warn('[App] 未知的警报类型:', parsed.subtype);
      return;
    }
    
    // 检查警报状态
    // 如果配置了 valueKey，则使用指定的键（如 smoke），否则使用默认的 status/alarm
    const statusKey = config.valueKey || 'status';
    const alarmStatus = parsed.data[statusKey] || parsed.data.status || parsed.data.alarm || 'unknown';
    const alarmMessage = parsed.data.message || '';
    const alarmValue = parsed.data.value;
    
    console.log(`[App] 警报状态检查: ${parsed.subtype}, 键=${statusKey}, 值=${alarmStatus}`);
    
    // 🔥 如果是 alwaysAlert 类型（temperature、humidity、gas_leak），直接弹窗
    const shouldAlert = config.alwaysAlert || 
                       alarmStatus === 'detected' || 
                       alarmStatus === 'warning' || 
                       alarmStatus === true;
    
    if (shouldAlert) {
      // 警报触发
      console.log(`[App] ${config.title} 触发！${config.alwaysAlert ? '（直接弹窗）' : ''}`);
      
      // 🚨 防抖检查：是否应该弹窗
      if (!this.shouldShowAlarm(parsed.subtype)) {
        // 虽然不弹窗，但依然更新监控窗口
        if (config.showInMonitor) {
          this.notifyMonitorAlarm(parsed.subtype, {
            type: config.monitorKey,
            message: alarmMessage,
            value: alarmValue,
            icon: config.icon,
            color: config.color
          });
        }
        return; // 跳过弹窗
      }
      
      // ✅ 标记为正在显示
      this.markAlarmShown(parsed.subtype);
      
      // 震动提醒
      if (config.vibrate === 'long') {
        wx.vibrateLong({
          success: () => console.log(`[App] ${config.icon} 警报震动提醒已触发（长震动）`),
          fail: (err) => console.error('[App] 震动提醒失败:', err)
        });
      } else {
        wx.vibrateShort({
          type: config.vibrate,
          success: () => console.log(`[App] ${config.icon} 警报震动提醒已触发`),
          fail: (err) => console.error('[App] 震动提醒失败:', err)
        });
      }
      
      // 构建警报内容
      let content = alarmMessage || `检测到${config.title.replace(/[🚨⚠️💧🌡️]/g, '').trim()}！`;
      if (alarmValue !== undefined && alarmValue !== null) {
        content += `\n\n当前值: ${alarmValue}`;
      }
      content += '\n\n请注意安全，采取相应措施！';
      
      // 弹窗警报
      const alarmType = parsed.subtype; // 保存警报类型用于回调
      wx.showModal({
        title: config.title,
        content: content,
        showCancel: true,
        cancelText: '知道了',
        confirmText: '查看详情',
        confirmColor: config.color,
        success: (res) => {
          // 🚨 弹窗关闭时，标记为已关闭（可以再次弹窗）
          this.markAlarmClosed(alarmType);
          
          if (res.confirm) {
            wx.switchTab({
              url: config.redirectUrl,
              fail: () => {
                wx.navigateTo({ url: config.redirectUrl });
              }
            });
          }
          
          // 弹窗关闭后，如果需要在监控窗口显示警报，通知监控页面
          if (config.showInMonitor) {
            this.notifyMonitorAlarm(alarmType, {
              type: config.monitorKey,
              message: alarmMessage,
              value: alarmValue,
              icon: config.icon,
              color: config.color
            });
          }
        },
        fail: () => {
          // 弹窗失败时也要标记为已关闭
          this.markAlarmClosed(alarmType);
        }
      });
      
      // 更新全局警报状态
      this.globalData.systemStatus.alarmLevel = Math.max(
        this.globalData.systemStatus.alarmLevel, 
        2
      );
      
    } else if (alarmStatus === 'clean' || alarmStatus === 'normal' || alarmStatus === false) {
      // 警报解除
      console.log(`[App] ${config.title} 解除`);
      
      // 🚨 清除防抖状态，允许下次立即弹窗
      this.markAlarmClosed(parsed.subtype);
      
      // 如果在监控窗口显示，通知清除
      if (config.showInMonitor) {
        this.notifyMonitorAlarmClear(parsed.subtype, config.monitorKey);
      }
      
      // 通知页面更新
      this.notifyAlarmClear(parsed.subtype);
    }
  },

  /**
   * 处理状态消息
   * @param {object} status - 状态数据
   */
  handleStatusMessage(status) {
    console.log('[App] 处理状态消息:', status);
    // 可以在这里处理系统状态消息
  },

  /**
   * ✅ TVOC告警检测（已废弃，改为基于MQTT消息）
   * @param {number} tvocValue - TVOC浓度值
   */
  checkTVOCAlert(tvocValue) {
    // ✅ TVOC警报已改为基于MQTT消息触发
    // 服务器会根据阈值发送警报到 home/alarm/tvoc 主题
    // 此方法已废弃，保留仅为兼容性
    console.log('[App] TVOC警报已改为基于MQTT消息，不再使用自动判断');
  },

  /**
   * 发送控制命令
   * @param {string} commandKey - 命令键
   * @param {boolean} value - 命令值
   */
  sendControlCommand(commandKey, value) {
    if (!this.globalData.mqttConnected) {
      wx.showToast({
        title: 'MQTT未连接',
        icon: 'error'
      });
      return;
    }
    
    console.log('[App] 发送控制命令:', commandKey, value);
    mqttManager.sendControlCommand(commandKey, value);
  },

  /**
   * 发送传感器数据
   * @param {object} data - 传感器数据
   */
  sendSensorData(data) {
    if (!this.globalData.mqttConnected) {
      console.warn('[App] MQTT未连接，无法发送传感器数据');
      return;
    }
    
    mqttManager.sendSensorData(data);
  },

  /**
   * 添加消息到历史记录
   * @param {object} message - 消息对象
   */
  addMessageToHistory(message) {
    const history = this.globalData.messageHistory;
    history.push({
      ...message,
      timestamp: Date.now()
    });
    
    // 限制历史记录大小
    if (history.length > this.globalData.maxHistorySize) {
      history.shift();
    }
  },

  /**
   * 获取消息历史
   * @returns {Array} 消息历史数组
   */
  getMessageHistory() {
    return this.globalData.messageHistory;
  },

  /**
   * 清空消息历史
   */
  clearMessageHistory() {
    this.globalData.messageHistory = [];
  },

  /**
   * 通知所有页面MQTT状态更新
   * @param {string} status - 状态
   */
  notifyMqttStatusUpdate(status) {
    const pages = getCurrentPages();
    pages.forEach(page => {
      if (page.onMqttStatusUpdate && typeof page.onMqttStatusUpdate === 'function') {
        page.onMqttStatusUpdate(status);
      }
    });
  },

  /**
   * 通知所有页面收到消息
   * @param {object} message - 消息对象
   */
  notifyMessageReceived(message) {
    const pages = getCurrentPages();
    pages.forEach(page => {
      if (page.onMqttMessageReceived && typeof page.onMqttMessageReceived === 'function') {
        page.onMqttMessageReceived(message);
      }
    });
  },

  /**
   * 通知所有页面警报已清除
   * @param {string} alarmType - 警报类型
   */
  notifyAlarmClear(alarmType) {
    const pages = getCurrentPages();
    pages.forEach(page => {
      if (page.onAlarmClear && typeof page.onAlarmClear === 'function') {
        page.onAlarmClear(alarmType);
      }
    });
  },

  /**
   * 通知监控页面显示警报（在监控窗口中）
   * @param {string} alarmType - 警报类型
   * @param {object} alarmData - 警报数据
   */
  notifyMonitorAlarm(alarmType, alarmData) {
    const pages = getCurrentPages();
    pages.forEach(page => {
      if (page.onMonitorAlarm && typeof page.onMonitorAlarm === 'function') {
        page.onMonitorAlarm(alarmType, alarmData);
      }
    });
  },

  /**
   * 通知监控页面清除警报（在监控窗口中）
   * @param {string} alarmType - 警报类型
   * @param {string} monitorKey - 监控窗口标识
   */
  notifyMonitorAlarmClear(alarmType, monitorKey) {
    const pages = getCurrentPages();
    pages.forEach(page => {
      if (page.onMonitorAlarmClear && typeof page.onMonitorAlarmClear === 'function') {
        page.onMonitorAlarmClear(alarmType, monitorKey);
      }
    });
  },

  /**
   * 获取MQTT状态
   * @returns {object} MQTT状态对象
   */
  getMqttStatus() {
    return {
      connected: this.globalData.mqttConnected,
      status: this.globalData.mqttStatus,
      ...mqttManager.getStatus()
    };
  }
});
