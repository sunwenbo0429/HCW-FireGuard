// pages/control/control.js - 控制页面逻辑

const app = getApp()

Page({
  data: {
    // 系统状态（初始值，等待MQTT数据）
    systemStatus: {
      isOnline: false,
      alarmLevel: 0,
      temperature: '--',
      humidity: '--',
      pressure: '--'
    },
    
    // 控制状态
    controlStates: {
      level1: {
        alarmLight: false,
        uploadAlarm: false
      },
      level2: {
        closeVentilation: false,
        closePipeline: false,
        alarm: false,
        fireExtinguisher: false
      },
      level3: {
        alarmSound: false,
        alarmLight: false,
        alarmVibration: false,
        enhanceExtinguisher: false
      }
    },
    
    // 响应级别状态
    responseStates: {
      level1: { active: false },
      level2: { active: false },
      level3: { active: false }
    },
    
    // 温度状态文本
    temperatureStatus: '温度正常'
  },

  onLoad() {
    console.log('控制页面加载');
    this.initPage();
  },

  onShow() {
    console.log('控制页面显示');
    this.refreshData();
  },

  onPullDownRefresh() {
    console.log('下拉刷新');
    this.refreshData();
    setTimeout(() => {
      wx.stopPullDownRefresh();
    }, 1000);
  },

  onHide() {
    console.log('控制页面隐藏');
  },

  // 页面初始化
  initPage() {
    const status = app.getSystemStatus();
    const formattedStatus = {
      ...status,
      temperature: typeof status.temperature === 'number' ? parseFloat(status.temperature.toFixed(1)) : status.temperature,
      humidity: typeof status.humidity === 'number' ? parseFloat(status.humidity.toFixed(1)) : status.humidity,
      pressure: typeof status.pressure === 'number' ? parseFloat(status.pressure.toFixed(1)) : status.pressure
    };
    
    this.setData({
      systemStatus: formattedStatus,
      controlStates: app.getControlStates()
    });
    
    this.updateResponseStates();
    this.updateTemperatureStatus();
  },

  // 刷新数据
  refreshData() {
    const status = app.getSystemStatus();
    const formattedStatus = {
      ...status,
      temperature: typeof status.temperature === 'number' ? parseFloat(status.temperature.toFixed(1)) : status.temperature,
      humidity: typeof status.humidity === 'number' ? parseFloat(status.humidity.toFixed(1)) : status.humidity,
      pressure: typeof status.pressure === 'number' ? parseFloat(status.pressure.toFixed(1)) : status.pressure
    };
    
    this.setData({
      systemStatus: formattedStatus,
      controlStates: app.getControlStates()
    });
    
    this.updateResponseStates();
    this.updateTemperatureStatus();
  },

  // 系统状态更新回调
  onSystemStatusUpdate(status) {
    // 格式化数值显示
    const formattedStatus = {
      ...status,
      temperature: typeof status.temperature === 'number' ? parseFloat(status.temperature.toFixed(1)) : status.temperature,
      humidity: typeof status.humidity === 'number' ? parseFloat(status.humidity.toFixed(1)) : status.humidity,
      pressure: typeof status.pressure === 'number' ? parseFloat(status.pressure.toFixed(1)) : status.pressure
    };
    
    this.setData({
      systemStatus: formattedStatus
    });
    this.updateTemperatureStatus();
  },

  // 控制状态更新回调
  onControlStateUpdate(level, control, state) {
    this.setData({
      [`controlStates.${level}.${control}`]: state
    });
    this.updateResponseStates();
  },

  // 控制重置回调
  onControlReset() {
    this.refreshData();
  },

  // MQTT状态更新回调
  onMqttStatusUpdate(status) {
    console.log('[Control] MQTT状态更新:', status);
    // 可以在这里更新UI显示MQTT连接状态
  },

  // MQTT消息接收回调
  onMqttMessageReceived(message) {
    console.log('[Control] 收到MQTT消息:', message.type);
    
    // 如果是控制命令，刷新控制状态显示
    if (message.type === 'control_command') {
      this.refreshData();
    }
  },

  // 切换控制状态
  toggleControl(e) {
    const { level, control } = e.currentTarget.dataset;
    const currentState = this.data.controlStates[level][control];
    const newState = !currentState;
    
    // 获取MQTT命令键映射
    const commandKeyMap = {
      level1: {
        alarmLight: 'open_alarm_light',
        uploadAlarm: 'upload_alarm'
      },
      level2: {
        closeVentilation: 'close_ventilation',
        closePipeline: 'close_pipeline',
        alarm: 'open_secondary_alarm',
        fireExtinguisher: 'open_fire_extinguisher'
      },
      level3: {
        alarmSound: 'open_tertiary_alarm',
        alarmLight: 'open_tertiary_light',
        alarmVibration: 'open_alarm_vibration',
        enhanceExtinguisher: 'increase_fire_extinguisher'
      }
    };
    
    // 发送MQTT控制命令
    const commandKey = commandKeyMap[level] && commandKeyMap[level][control];
    if (commandKey) {
      console.log('[Control] 发送MQTT命令:', commandKey, '=', newState);
      app.sendControlCommand(commandKey, newState);
    }
    
    // 执行控制操作
    this.executeControlAction(level, control, newState);
    
    // 更新全局状态
    app.updateControlState(level, control, newState);
    
    // 更新本地状态
    this.setData({
      [`controlStates.${level}.${control}`]: newState
    });
    
    this.updateResponseStates();
    
    // 显示操作反馈
    const actionText = e.currentTarget.innerText || this.getControlText(level, control);
    wx.showToast({
      title: `${actionText} ${newState ? '已开启' : '已关闭'}`,
      icon: newState ? 'success' : 'none',
      duration: 1500
    });
  },

  // 开关变化回调
  onSwitchChange(e) {
    const { level, control } = e.currentTarget.dataset;
    const newState = e.detail.checked;
    
    // 获取MQTT命令键映射
    const commandKeyMap = {
      level1: {
        alarmLight: 'open_alarm_light',
        uploadAlarm: 'upload_alarm'
      },
      level2: {
        closeVentilation: 'close_ventilation',
        closePipeline: 'close_pipeline',
        alarm: 'open_secondary_alarm',
        fireExtinguisher: 'open_fire_extinguisher'
      },
      level3: {
        alarmSound: 'open_tertiary_alarm',
        alarmLight: 'open_tertiary_light',
        alarmVibration: 'open_alarm_vibration',
        enhanceExtinguisher: 'increase_fire_extinguisher'
      }
    };
    
    // 🔥 发送MQTT控制命令
    const commandKey = commandKeyMap[level] && commandKeyMap[level][control];
    if (commandKey) {
      console.log('[Control] 发送MQTT命令:', commandKey, '=', newState);
      app.sendControlCommand(commandKey, newState);
    }
    
    // 执行控制操作
    this.executeControlAction(level, control, newState);
    
    // 更新全局状态
    app.updateControlState(level, control, newState);
    
    // 更新本地状态
    this.setData({
      [`controlStates.${level}.${control}`]: newState
    });
    
    this.updateResponseStates();
  },

  // 执行具体的控制操作
  executeControlAction(level, control, state) {
    console.log(`执行控制: ${level}.${control} = ${state}`);
    
    switch (`${level}.${control}`) {
      case 'level1.alarmLight':
        this.executeAlarmLight1(state);
        break;
      case 'level1.uploadAlarm':
        this.executeUploadAlarm(state);
        break;
      case 'level2.closeVentilation':
        this.executeCloseVentilation(state);
        break;
      case 'level2.closePipeline':
        this.executeClosePipeline(state);
        break;
      case 'level2.alarm':
        this.executeAlarm(state);
        break;
      case 'level2.fireExtinguisher':
        this.executeFireExtinguisher(state);
        break;
      case 'level3.alarmSound':
        this.executeAlarmSound(state);
        break;
      case 'level3.alarmLight':
        this.executeAlarmLight3(state);
        break;
      case 'level3.alarmVibration':
        this.executeAlarmVibration(state);
        break;
      case 'level3.enhanceExtinguisher':
        this.executeEnhanceExtinguisher(state);
        break;
    }
  },

  // 各种控制操作的具体实现
  executeAlarmLight1(state) {
    console.log(`一级警报灯 ${state ? '开启' : '关闭'}`);
    if (state) {
      // 可以添加视觉效果
    }
  },

  executeUploadAlarm(state) {
    console.log(`警报上传 ${state ? '开启' : '关闭'}`);
    if (state) {
      wx.showToast({
        title: '正在上传警报...',
        icon: 'loading'
      });
    }
  },

  executeCloseVentilation(state) {
    console.log(`通风系统 ${state ? '关闭' : '开启'}`);
  },

  executeClosePipeline(state) {
    console.log(`输送管道 ${state ? '关闭' : '开启'}`);
  },

  executeAlarm(state) {
    console.log(`警报系统 ${state ? '激活' : '停止'}`);
    if (state) {
      wx.vibrateShort({
        type: 'medium'
      });
    }
  },

  executeFireExtinguisher(state) {
    console.log(`灭火器 ${state ? '启动' : '停止'}`);
  },

  executeAlarmSound(state) {
    console.log(`声音警报 ${state ? '开启' : '关闭'}`);
    if (state) {
      wx.vibrateShort({
        type: 'heavy'
      });
    }
  },

  executeAlarmLight3(state) {
    console.log(`三级警报灯 ${state ? '开启' : '关闭'}`);
  },

  executeAlarmVibration(state) {
    console.log(`震动警报 ${state ? '开启' : '关闭'}`);
    if (state) {
      wx.vibrateShort({
        type: 'heavy'
      });
      // 持续震动
      setTimeout(() => {
        wx.vibrateShort({ type: 'heavy' });
      }, 500);
    }
  },

  executeEnhanceExtinguisher(state) {
    console.log(`增强灭火器 ${state ? '启动' : '停止'}`);
  },

  // 更新响应级别状态
  updateResponseStates() {
    const states = this.data.controlStates;
    
    // 检查各级别是否有激活的控制
    const level1Active = Object.values(states.level1).some(state => state);
    const level2Active = Object.values(states.level2).some(state => state);
    const level3Active = Object.values(states.level3).some(state => state);
    
    this.setData({
      'responseStates.level1.active': level1Active,
      'responseStates.level2.active': level2Active,
      'responseStates.level3.active': level3Active
    });
  },

  // 更新温度状态
  updateTemperatureStatus() {
    const temp = this.data.systemStatus.temperature;
    let status = '温度正常';
    
    if (temp > 80) {
      status = '温度过高！';
    } else if (temp > 60) {
      status = '温度偏高';
    } else if (temp < 0) {
      status = '温度过低';
    }
    
    this.setData({
      temperatureStatus: status
    });
  },

  // 重置响应级别
  resetResponseLevel(e) {
    const { level } = e.currentTarget.dataset;
    
    wx.showModal({
      title: '重置确认',
      content: `是否重置${level === 'level1' ? '一' : level === 'level2' ? '二' : '三'}级响应的所有控制？`,
      confirmText: '重置',
      cancelText: '取消',
      success: (res) => {
        if (res.confirm) {
          this.performResetLevel(level);
        }
      }
    });
  },

  // 执行级别重置
  performResetLevel(level) {
    const controls = Object.keys(this.data.controlStates[level]);
    
    controls.forEach(control => {
      app.updateControlState(level, control, false);
      this.setData({
        [`controlStates.${level}.${control}`]: false
      });
    });
    
    this.updateResponseStates();
    
    wx.showToast({
      title: '重置完成',
      icon: 'success'
    });
  },

  // 紧急停止
  emergencyStop() {
    // 震动提醒
    wx.vibrateShort({
      type: 'heavy',
      success: () => {
        console.log('[Control] 紧急停止震动提醒已触发');
      },
      fail: (err) => {
        console.error('[Control] 紧急停止震动提醒失败:', err);
      }
    });
    
    wx.showModal({
      title: '🚨 紧急停止',
      content: '确认紧急停止所有控制操作？此操作将立即关闭所有激活的控制项。',
      confirmText: '确认',
      cancelText: '取消',
      confirmColor: '#e53e3e',
      success: (res) => {
        if (res.confirm) {
          this.performEmergencyStop();
        }
      }
    });
  },

  // 执行紧急停止
  performEmergencyStop() {
    wx.showLoading({
      title: '紧急停止中...'
    });
    
    // 关闭所有控制
    app.resetAllControls();
    
    setTimeout(() => {
      wx.hideLoading();
      this.refreshData();
      
      wx.showToast({
        title: '紧急停止完成',
        icon: 'success'
      });
      
      // 强震动反馈
      wx.vibrateShort({
        type: 'heavy'
      });
    }, 1500);
  },

  // 重置所有控制
  resetAllControls() {
    wx.showModal({
      title: '重置所有控制',
      content: '是否重置所有级别的控制状态？',
      confirmText: '重置',
      cancelText: '取消',
      success: (res) => {
        if (res.confirm) {
          app.resetAllControls();
          this.refreshData();
        }
      }
    });
  },

  // 自动响应
  autoResponse() {
    const alarmLevel = this.data.systemStatus.alarmLevel;
    
    if (alarmLevel === 0) {
      wx.showToast({
        title: '当前无需响应',
        icon: 'none'
      });
      return;
    }
    
    wx.showModal({
      title: '自动响应',
      content: `检测到${alarmLevel}级警报，是否启动自动响应程序？`,
      confirmText: '启动',
      cancelText: '取消',
      success: (res) => {
        if (res.confirm) {
          this.performAutoResponse(alarmLevel);
        }
      }
    });
  },

  // 执行自动响应
  performAutoResponse(level) {
    wx.showLoading({
      title: '启动自动响应...'
    });
    
    setTimeout(() => {
      // 根据警报级别激活相应控制
      if (level >= 1) {
        app.updateControlState('level1', 'alarmLight', true);
        app.updateControlState('level1', 'uploadAlarm', true);
      }
      
      if (level >= 2) {
        app.updateControlState('level2', 'closeVentilation', true);
        app.updateControlState('level2', 'alarm', true);
        app.updateControlState('level2', 'fireExtinguisher', true);
      }
      
      if (level >= 3) {
        app.updateControlState('level3', 'alarmSound', true);
        app.updateControlState('level3', 'alarmLight', true);
        app.updateControlState('level3', 'alarmVibration', true);
        app.updateControlState('level3', 'enhanceExtinguisher', true);
      }
      
      wx.hideLoading();
      this.refreshData();
      
      wx.showToast({
        title: `${level}级响应已激活`,
        icon: 'success'
      });
      
      // 震动反馈
      wx.vibrateShort({
        type: 'heavy'
      });
    }, 2000);
  },

  // 获取控制文本
  getControlText(level, control) {
    const texts = {
      'level1.alarmLight': '打开警报灯',
      'level1.uploadAlarm': '上传警报',
      'level2.closeVentilation': '关闭通风',
      'level2.closePipeline': '关闭输送管道',
      'level2.alarm': '报警',
      'level2.fireExtinguisher': '开启灭火器',
      'level3.alarmSound': '打开警报器',
      'level3.alarmLight': '打开警报灯',
      'level3.alarmVibration': '打开警报震动',
      'level3.enhanceExtinguisher': '加大灭火器'
    };
    return texts[`${level}.${control}`] || '未知控制';
  }
});
