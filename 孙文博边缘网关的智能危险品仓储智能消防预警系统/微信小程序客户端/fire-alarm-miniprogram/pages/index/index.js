// pages/index/index.js - 首页逻辑

const app = getApp()
const mqttConfig = require('../../utils/mqttConfig.js')

Page({
  data: {
    // 系统状态（初始值为"--"，等待MQTT数据）
    systemStatus: {
      isOnline: false,
      alarmLevel: 0,
      temperature: '--',
      humidity: '--',
      tvoc: '--'
    },
    
    // 警报级别文本
    alarmLevelText: {
      0: '正常',
      1: '一级警报',
      2: '二级警报',
      3: '三级警报'
    },
    
    // 警报消息
    alarmMessages: {
      1: '检测到异常数值，请注意监控',
      2: '系统存在风险，建议立即处理',
      3: '紧急情况！请立即采取应急措施！'
    },
    
    // 图表配置
    chartConfig: {
      isRunning: false
    },
    
    // UI状态
    isRefreshing: false,
    activeControlsCount: 0,
    lastUpdateTime: '',
    uptime: '',
    deviceId: '',
    
    // MQTT连接状态
    mqttConnected: false,
    mqttConnecting: false,
    
    // MQTT服务器配置
    mqttHost: '120.55.7.128',
    mqttPort: 8083,
    mqttPath: '/mqtt',
    
    // 📋 服务器地址选项
    serverOptions: ['120.55.7.128', '218.244.140.203'],
    
    // MQTT消息日志
    mqttMessages: [],
    maxMessages: 50,
    scrollToMsg: ''
  },

  onLoad() {
    console.log('首页加载');
    this.initPage();
  },

  onShow() {
    console.log('首页显示');
    this.refreshData();
    this.startStatusUpdate();
    this.checkMqttConnection();
    this.setupMqttListener();
  },

  onHide() {
    console.log('首页隐藏');
    this.stopStatusUpdate();
  },

  // 页面初始化
  initPage() {
    // 生成设备ID
    const deviceId = 'FAD-' + Date.now().toString(36).toUpperCase().slice(-8);
    
    // 获取系统信息
    const systemInfo = wx.getSystemInfoSync();
    
    // 获取系统状态并格式化
    const status = app.getSystemStatus();
    const formattedStatus = {
      ...status,
      temperature: typeof status.temperature === 'number' ? status.temperature.toFixed(1) : '0.0',
      humidity: typeof status.humidity === 'number' ? status.humidity.toFixed(1) : '0.0',
      tvoc: typeof status.tvoc === 'number' ? status.tvoc.toFixed(0) : '0'
    };
    
    this.setData({
      deviceId: deviceId,
      lastUpdateTime: this.formatTime(new Date()),
      systemStatus: formattedStatus,
      chartConfig: app.globalData.chartConfig,
      mqttConnected: app.globalData.mqttConnected || false,
      // 加载MQTT配置
      mqttHost: mqttConfig.server.host || '120.55.7.128',
      mqttPort: mqttConfig.server.port || 8083,
      mqttPath: mqttConfig.server.path || '/mqtt'
    });
    
    // 计算激活的控制数量
    this.updateActiveControlsCount();
    
    // 启动运行时间计时器
    this.startUptimeTimer();
  },

  // 刷新数据
  refreshData() {
    // 从全局状态更新本地数据
    const status = app.getSystemStatus();
    const formattedStatus = {
      ...status,
      temperature: typeof status.temperature === 'number' ? status.temperature.toFixed(1) : '--',
      humidity: typeof status.humidity === 'number' ? status.humidity.toFixed(1) : '--',
      pressure: typeof status.pressure === 'number' ? status.pressure.toFixed(1) : '--'
    };
    
    this.setData({
      systemStatus: formattedStatus,
      chartConfig: app.globalData.chartConfig,
      lastUpdateTime: this.formatTime(new Date()),
      mqttConnected: app.globalData.mqttConnected || false
    });
    
    this.updateActiveControlsCount();
  },

  // 开始状态更新
  startStatusUpdate() {
    this.statusTimer = setInterval(() => {
      // 只更新时间戳，不生成模拟数据，等待MQTT数据更新
      this.setData({
        lastUpdateTime: this.formatTime(new Date())
      });
    }, 3000); // 每3秒更新一次时间戳
  },

  // 停止状态更新
  stopStatusUpdate() {
    if (this.statusTimer) {
      clearInterval(this.statusTimer);
      this.statusTimer = null;
    }
  },

  // 启动运行时间计时器
  startUptimeTimer() {
    const startTime = Date.now();
    
    this.uptimeTimer = setInterval(() => {
      const uptime = Date.now() - startTime;
      this.setData({
        uptime: this.formatUptime(uptime)
      });
    }, 1000);
  },

  // 系统状态更新回调
  onSystemStatusUpdate(status) {
    // 格式化数值显示
    const formattedStatus = {
      ...status,
      temperature: typeof status.temperature === 'number' ? status.temperature.toFixed(1) : status.temperature,
      humidity: typeof status.humidity === 'number' ? status.humidity.toFixed(1) : status.humidity,
      pressure: typeof status.pressure === 'number' ? status.pressure.toFixed(1) : status.pressure
    };
    
    this.setData({
      systemStatus: formattedStatus,
      lastUpdateTime: this.formatTime(new Date())
    });
  },

  // 控制状态更新回调
  onControlStateUpdate() {
    this.updateActiveControlsCount();
  },

  // 控制重置回调
  onControlReset() {
    this.updateActiveControlsCount();
    wx.showToast({
      title: '控制已重置',
      icon: 'success'
    });
  },

  // 更新激活控制数量
  updateActiveControlsCount() {
    const controlStates = app.getControlStates();
    let count = 0;
    
    // 统计所有激活的控制
    Object.keys(controlStates).forEach(level => {
      Object.keys(controlStates[level]).forEach(control => {
        if (controlStates[level][control]) {
          count++;
        }
      });
    });
    
    this.setData({
      activeControlsCount: count
    });
  },

  // 导航到控制页面
  navigateToControl() {
    wx.switchTab({
      url: '/pages/control/control'
    });
  },

  // 导航到监控页面
  navigateToMonitor() {
    wx.switchTab({
      url: '/pages/monitor/monitor'
    });
  },

  // 导航到MQTT测试页面
  navigateToMqttTest() {
    wx.navigateTo({
      url: '/pages/mqtt-test/mqtt-test'
    });
  },

  // 检查MQTT连接状态
  checkMqttConnection() {
    const mqttManager = app.globalData.mqttManager;
    if (mqttManager) {
      const isConnected = mqttManager.isConnectedMethod ? mqttManager.isConnectedMethod() : mqttManager.isConnected;
      this.setData({ mqttConnected: isConnected });
    }
  },

  // 设置MQTT消息监听
  setupMqttListener() {
    const mqttManager = app.globalData.mqttManager;
    if (!mqttManager) {
      console.log('[Index] MQTT管理器未初始化');
      return;
    }

    // 监听MQTT消息
    mqttManager.onMessage((topic, payload) => {
      console.log('[Index] 收到MQTT消息:', { topic, payload });
      this.handleMqttMessage(topic, payload);
    });

    // 监听MQTT连接状态变化
    mqttManager.onStatus((statusInfo) => {
      console.log('[Index] MQTT状态变化:', statusInfo);
      
      // 更新连接状态
      const isConnected = statusInfo.status === 'connected';
      this.setData({
        mqttConnected: isConnected,
        mqttConnecting: statusInfo.status === 'connecting'
      });
      
      // 更新全局状态
      app.globalData.mqttConnected = isConnected;
    });

    console.log('[Index] MQTT消息监听器和状态监听器已设置');
  },

  // 处理MQTT消息
  handleMqttMessage(topic, payload) {
    try {
      // 解析消息内容
      let data = payload;
      if (typeof payload === 'string') {
        try {
          data = JSON.parse(payload);
        } catch (e) {
          data = { raw: payload };
        }
      }

      // 更新环境参数显示
      this.updateEnvironmentData(data);

      // 添加到消息日志
      this.addMqttMessage({
        topic: topic,
        data: data,
        timestamp: Date.now() // 使用时间戳而不是Date对象
      });

    } catch (error) {
      console.error('[Index] 处理MQTT消息失败:', error);
    }
  },

  // 更新环境数据显示
  updateEnvironmentData(data) {
    if (!data || typeof data !== 'object') {
      return;
    }

    // 准备更新的数据
    const updates = {};
    let hasUpdate = false;

    // 处理温度数据（支持 temperature/temp/tem 三种键名）
    const temperature = data.temperature !== undefined ? data.temperature : 
                       (data.temp !== undefined ? data.temp : data.tem);
    if (temperature !== undefined) {
      const tempValue = parseFloat(temperature);
      if (!isNaN(tempValue)) {
        updates['systemStatus.temperature'] = tempValue.toFixed(1);
        hasUpdate = true;
      }
    }

    // 处理湿度数据（支持 humidity/hum 两种键名）
    const humidity = data.humidity !== undefined ? data.humidity : data.hum;
    if (humidity !== undefined) {
      const humValue = parseFloat(humidity);
      if (!isNaN(humValue)) {
        updates['systemStatus.humidity'] = humValue.toFixed(1);
        hasUpdate = true;
      }
    }

    // 处理TVOC数据
    if (data.tvoc !== undefined) {
      const tvocValue = parseFloat(data.tvoc);
      if (!isNaN(tvocValue)) {
        updates['systemStatus.tvoc'] = tvocValue.toFixed(0);
        hasUpdate = true;
      }
    }

    // 如果有数据更新，则更新显示
    if (hasUpdate) {
      this.setData(updates);
      console.log('[Index] 环境数据已更新:', updates);
    }
  },

  // 添加MQTT消息到日志
  addMqttMessage(message) {
    const messages = [...this.data.mqttMessages]; // 创建新数组避免直接修改
    
    // 确保有时间戳（使用时间戳数字，而不是Date对象）
    if (!message.timestamp) {
      message.timestamp = Date.now();
    } else if (message.timestamp instanceof Date) {
      // 如果是Date对象，转换为时间戳
      message.timestamp = message.timestamp.getTime();
    }
    
    // 添加消息ID和唯一标识
    message.id = 'msg_' + Date.now() + '_' + Math.random().toString(36).substr(2, 9);
    
    // 添加到消息列表开头
    messages.unshift(message);
    
    // 限制消息数量
    if (messages.length > this.data.maxMessages) {
      messages.pop();
    }
    
    // 使用更平滑的更新方式，避免闪烁
    this.setData({
      mqttMessages: messages
    }, () => {
      // 更新完成后取消滚动目标，避免重复滚动
      this.setData({
        scrollToMsg: ''
      });
    });
    
    console.log('[Index] MQTT消息已添加到日志:', message);
  },

  // 清空MQTT消息日志
  clearMqttMessages() {
    wx.showModal({
      title: '确认清空',
      content: '是否清空所有MQTT消息日志？',
      confirmText: '清空',
      cancelText: '取消',
      success: (res) => {
        if (res.confirm) {
          this.setData({
            mqttMessages: []
          });
          wx.showToast({
            title: '日志已清空',
            icon: 'success'
          });
        }
      }
    });
  },

  // 处理紧急响应
  handleEmergencyResponse() {
    // 震动提醒
    wx.vibrateShort({
      type: 'heavy',
      success: () => {
        console.log('[Index] 紧急响应震动提醒已触发');
      },
      fail: (err) => {
        console.error('[Index] 紧急响应震动提醒失败:', err);
      }
    });
    
    wx.showModal({
      title: '🚨 紧急响应',
      content: '是否启动自动应急响应程序？',
      confirmText: '启动',
      cancelText: '取消',
      confirmColor: '#ff4444',
      success: (res) => {
        if (res.confirm) {
          this.activateEmergencyResponse();
        }
      }
    });
  },

  // 启动应急响应
  activateEmergencyResponse() {
    wx.showLoading({
      title: '启动应急程序...'
    });
    
    // 模拟启动应急响应
    setTimeout(() => {
      // 自动激活三级响应所有控制
      const level3Controls = ['alarmSound', 'alarmLight', 'alarmVibration', 'enhanceExtinguisher'];
      level3Controls.forEach(control => {
        app.updateControlState('level3', control, true);
      });
      
      wx.hideLoading();
      wx.showToast({
        title: '应急程序已启动',
        icon: 'success'
      });
      
      // 设备震动
      wx.vibrateShort({
        type: 'heavy'
      });
      
      // 跳转到控制页面
      setTimeout(() => {
        this.navigateToControl();
      }, 1500);
      
    }, 2000);
  },

  // 确认警报
  acknowledgeAlarm() {
    // 震动提醒
    wx.vibrateShort({
      type: 'medium',
      success: () => {
        console.log('[Index] 确认警报震动提醒已触发');
      },
      fail: (err) => {
        console.error('[Index] 确认警报震动提醒失败:', err);
      }
    });
    
    wx.showModal({
      title: '⚠️ 确认警报',
      content: '确认已知悉当前警报状态，是否重置警报级别？',
      confirmText: '重置',
      cancelText: '保持',
      confirmColor: '#ff9800',
      success: (res) => {
        if (res.confirm) {
          app.updateSystemStatus({ alarmLevel: 0 });
          wx.showToast({
            title: '警报已重置',
            icon: 'success'
          });
        }
      }
    });
  },

  // 刷新系统状态
  refreshSystemStatus() {
    if (this.data.isRefreshing) return;
    
    this.setData({ isRefreshing: true });
    
    // 不生成模拟数据，只刷新当前状态
    setTimeout(() => {
      this.setData({
        isRefreshing: false,
        lastUpdateTime: this.formatTime(new Date())
      });
      
      wx.showToast({
        title: '刷新完成',
        icon: 'success'
      });
    }, 500);
  },

  // 重置所有控制
  resetAllControls() {
    wx.showModal({
      title: '重置确认',
      content: '是否重置所有控制状态？此操作不可撤销。',
      confirmText: '重置',
      cancelText: '取消',
      success: (res) => {
        if (res.confirm) {
          app.resetAllControls();
          this.updateActiveControlsCount();
        }
      }
    });
  },

  // 导出系统报告
  exportSystemReport() {
    wx.showLoading({
      title: '生成报告中...'
    });
    
    // 模拟报告生成
    setTimeout(() => {
      const report = this.generateSystemReport();
      
      // 保存到本地存储
      wx.setStorageSync('system_report', report);
      
      wx.hideLoading();
      wx.showModal({
        title: '报告生成成功',
        content: '系统报告已生成，是否查看详情？',
        confirmText: '查看',
        cancelText: '关闭',
        success: (res) => {
          if (res.confirm) {
            this.showReportDetails(report);
          }
        }
      });
    }, 2000);
  },

  // 生成系统报告
  generateSystemReport() {
    const status = this.data.systemStatus;
    const controls = app.getControlStates();
    
    return {
      timestamp: new Date().toISOString(),
      deviceId: this.data.deviceId,
      systemStatus: status,
      controlStates: controls,
      activeControlsCount: this.data.activeControlsCount,
      uptime: this.data.uptime,
      summary: {
        status: status.alarmLevel === 0 ? '正常' : '异常',
        riskLevel: status.alarmLevel === 0 ? '低' : status.alarmLevel === 1 ? '中' : '高',
        recommendation: this.getRecommendation(status.alarmLevel)
      }
    };
  },

  // 显示报告详情
  showReportDetails(report) {
    const content = `设备ID: ${report.deviceId}\n状态: ${report.summary.status}\n风险等级: ${report.summary.riskLevel}\n激活控制: ${report.activeControlsCount}个\n运行时间: ${this.data.uptime}`;
    
    wx.showModal({
      title: '系统报告详情',
      content: content,
      showCancel: false,
      confirmText: '确定'
    });
  },

  // 获取建议
  getRecommendation(alarmLevel) {
    const recommendations = {
      0: '系统运行正常，继续保持监控',
      1: '建议检查传感器数据，确认环境状况',
      2: '建议启动二级响应措施，加强监控',
      3: '立即启动三级应急响应，确保人员安全'
    };
    return recommendations[alarmLevel] || '请联系技术支持';
  },

  // 格式化时间
  formatTime(date) {
    const year = date.getFullYear();
    const month = (date.getMonth() + 1).toString().padStart(2, '0');
    const day = date.getDate().toString().padStart(2, '0');
    const hour = date.getHours().toString().padStart(2, '0');
    const minute = date.getMinutes().toString().padStart(2, '0');
    const second = date.getSeconds().toString().padStart(2, '0');
    
    return `${year}-${month}-${day} ${hour}:${minute}:${second}`;
  },

  // 格式化运行时间
  formatUptime(milliseconds) {
    const seconds = Math.floor(milliseconds / 1000);
    const minutes = Math.floor(seconds / 60);
    const hours = Math.floor(minutes / 60);
    const days = Math.floor(hours / 24);
    
    if (days > 0) {
      return `${days}天 ${hours % 24}小时`;
    } else if (hours > 0) {
      return `${hours}小时 ${minutes % 60}分钟`;
    } else if (minutes > 0) {
      return `${minutes}分钟 ${seconds % 60}秒`;
    } else {
      return `${seconds}秒`;
    }
  },

  // ========== MQTT配置输入事件 ==========
  
  // 服务器地址输入
  onMqttHostInput(e) {
    this.setData({ mqttHost: e.detail.value });
    console.log('[Index] MQTT服务器地址:', e.detail.value);
  },

  // 📋 选择服务器地址
  onServerSelect(e) {
    const selectedIndex = e.detail.value;
    const selectedServer = this.data.serverOptions[selectedIndex];
    
    this.setData({ 
      mqttHost: selectedServer 
    });
    
    wx.showToast({
      title: `已选择: ${selectedServer}`,
      icon: 'success',
      duration: 1500
    });
    
    console.log('[Index] 选择服务器地址:', selectedServer);
  },

  // 端口号输入
  onMqttPortInput(e) {
    const port = parseInt(e.detail.value) || 8083;
    this.setData({ mqttPort: port });
    console.log('[Index] MQTT端口:', port);
  },

  // WebSocket路径输入
  onMqttPathInput(e) {
    this.setData({ mqttPath: e.detail.value });
    console.log('[Index] WebSocket路径:', e.detail.value);
  },

  // ========== MQTT快速配置 ==========
  
  // 使用本地服务器
  useLocalServer() {
    this.setData({
      mqttHost: '127.0.0.1',
      mqttPort: 8083,
      mqttPath: '/mqtt'
    });
    
    wx.showToast({
      title: '已设置为本地服务器',
      icon: 'success',
      duration: 2000
    });
    
    console.log('[Index] 切换到本地服务器: 127.0.0.1:8083');
  },

  // 使用公共服务器
  usePublicServer() {
    this.setData({
      mqttHost: 'broker.emqx.io',
      mqttPort: 8083,
      mqttPath: '/mqtt'
    });
    
    wx.showToast({
      title: '已设置为公共服务器',
      icon: 'success',
      duration: 2000
    });
    
    console.log('[Index] 切换到公共服务器: broker.emqx.io:8083');
  },

  // ========== MQTT连接控制 ==========
  
  // 连接MQTT
  connectMqtt() {
    const { mqttHost, mqttPort, mqttPath } = this.data;
    
    // 验证输入
    if (!mqttHost || mqttHost.trim() === '') {
      wx.showToast({
        title: '请输入服务器地址',
        icon: 'none',
        duration: 2000
      });
      return;
    }

    // 设置连接中状态
    this.setData({ mqttConnecting: true });

    console.log(`[Index] 开始连接MQTT: ws://${mqttHost}:${mqttPort}${mqttPath}`);

    const mqttManager = app.globalData.mqttManager;
    
    if (!mqttManager) {
      console.error('[Index] MQTT管理器未初始化');
      this.setData({ mqttConnecting: false });
      
      // 震动提醒
      wx.vibrateShort({
        type: 'medium',
        success: () => {
          console.log('[Index] MQTT管理器未初始化震动提醒已触发');
        },
        fail: (err) => {
          console.error('[Index] MQTT管理器未初始化震动提醒失败:', err);
        }
      });
      
      wx.showModal({
        title: '❌ 连接失败',
        content: 'MQTT管理器未初始化',
        showCancel: false,
        confirmColor: '#ff4444'
      });
      return;
    }

    // 更新全局配置
    mqttConfig.server.host = mqttHost;
    mqttConfig.server.port = mqttPort;
    mqttConfig.server.path = mqttPath;

    // 如果已连接，先断开
    const isConnected = mqttManager.isConnectedMethod ? mqttManager.isConnectedMethod() : mqttManager.isConnected;
    if (isConnected) {
      console.log('[Index] 断开现有连接...');
      mqttManager.disconnect();
      // 等待一下再连接
      setTimeout(() => {
        this.doConnect(mqttManager, mqttHost, mqttPort, mqttPath);
      }, 500);
    } else {
      this.doConnect(mqttManager, mqttHost, mqttPort, mqttPath);
    }
  },

  // 执行连接
  doConnect(mqttManager, mqttHost, mqttPort, mqttPath) {
    mqttManager.connect({
      host: mqttHost,
      port: mqttPort,
      path: mqttPath,
      clientId: 'FireAlarmMiniProgram_' + Math.random().toString(16).substr(2, 8),
      keepalive: 60,
      clean: true
    })
    .then(() => {
      console.log('[Index] MQTT连接成功');
      
      // 连接成功
      this.setData({
        mqttConnected: true,
        mqttConnecting: false
      });

      wx.showToast({
        title: '连接成功！',
        icon: 'success',
        duration: 2000
      });

      // 重新设置消息监听
      this.setupMqttListener();
    })
    .catch((error) => {
      console.error('[Index] MQTT连接失败:', error);
      
      this.setData({
        mqttConnected: false,
        mqttConnecting: false
      });

      // 震动提醒
      wx.vibrateShort({
        type: 'medium',
        success: () => {
          console.log('[Index] MQTT连接失败震动提醒已触发');
        },
        fail: (err) => {
          console.error('[Index] MQTT连接失败震动提醒失败:', err);
        }
      });

      wx.showModal({
        title: '❌ 连接失败',
        content: error.message || '无法连接到MQTT服务器，请检查服务器地址和端口是否正确',
        showCancel: false,
        confirmColor: '#ff4444'
      });
    });
  },

  // 断开MQTT连接
  async disconnectMqtt() {
    console.log('[Index] 断开MQTT连接');
    
    try {
      const mqttManager = app.globalData.mqttManager;
      
      if (mqttManager) {
        const isConnected = mqttManager.isConnectedMethod ? mqttManager.isConnectedMethod() : mqttManager.isConnected;
        if (isConnected) {
          await mqttManager.disconnect();
        }
      }

      this.setData({
        mqttConnected: false,
        mqttConnecting: false
      });

      wx.showToast({
        title: '已断开连接',
        icon: 'success',
        duration: 2000
      });

      console.log('[Index] MQTT连接已断开');

    } catch (error) {
      console.error('[Index] 断开连接失败:', error);
      
      wx.showToast({
        title: '断开失败',
        icon: 'none',
        duration: 2000
      });
    }
  },

  onUnload() {
    // 清理定时器
    this.stopStatusUpdate();
    if (this.uptimeTimer) {
      clearInterval(this.uptimeTimer);
    }
  }
});
