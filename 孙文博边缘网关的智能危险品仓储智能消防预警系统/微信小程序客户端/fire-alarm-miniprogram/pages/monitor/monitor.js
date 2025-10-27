// pages/monitor/monitor.js - 监控页面逻辑

const app = getApp()

Page({
  data: {
    // 监控状态
    isRunning: false,
    statusText: '已停止',
    updateInterval: 1000,
    
    // 传感器数据
    sensors: [
        { name: 'temperature', displayName: '温度传感器', unit: '°C', color: '#ff4444', currentValue: '--' },
        { name: 'humidity', displayName: '湿度传感器', unit: '%', color: '#44ff44', currentValue: '--' },
        { name: 'tvoc', displayName: 'TVOC传感器', unit: '(/50mg/m³)', color: '#4444ff', currentValue: '--' }
    ],
    
    // 监控窗口警报状态（在监控显示器中显示的警报）
    monitorAlarms: {
      temperature: {
        active: false,    // 是否激活
        message: '',      // 警报消息
        value: '',        // 警报值
        icon: '',         // 图标
        color: '',        // 颜色
        timer: null       // 超时定时器ID
      },
      humidity: {
        active: false,
        message: '',
        value: '',
        icon: '',
        color: '',
        timer: null
      },
      tvoc: {
        active: false,
        message: '',
        value: '',
        icon: '',
        color: '',
        timer: null
      }
    },
    
    // 警报自动清除超时时间（毫秒）- 10秒未收到新警报则自动清除
    alarmTimeout: 10000,
    
    // 传感器配置
    sensorConfigs: [
      { name: 'temperature', color: '#ff4444', styleIndex: 0, width: 2, visible: true },
      { name: 'humidity', color: '#44ff44', styleIndex: 0, width: 2, visible: true },
      { name: 'tvoc', color: '#4444ff', styleIndex: 0, width: 2, visible: true }
    ],
    
    // 选中的传感器
    selectedSensor: 'temperature',
    
    // 线条样式选项
    lineStyles: [
      { label: '实线', value: 'solid' },
      { label: '虚线', value: 'dashed' },
      { label: '点线', value: 'dotted' },
      { label: '点划线', value: 'dashdot' }
    ],
    
    // 数据统计
    sensorStats: [
      { name: 'temperature', displayName: '温度传感器', unit: '°C', color: '#ff4444', 
        current: '--', max: '--', min: '--', avg: '--' },
        { name: 'humidity', displayName: '湿度传感器', unit: '%', color: '#44ff44', 
          current: '--', max: '--', min: '--', avg: '--' },
        { name: 'tvoc', displayName: 'TVOC传感器', unit: '(/50mg/m³)', color: '#4444ff', 
          current: '--', max: '--', min: '--', avg: '--' }
    ],
    
    // 导出信息
    totalDataPoints: 0,
    dataTimeSpan: '0分钟'
  },

  // 图表相关变量
  chartData: {
    temperature: [],
    humidity: [],
    tvoc: []
  },
  chartLabels: [],
  maxDataPoints: 50,
  startTime: null,
  canvasContext: null,
  chartWidth: 0,
  chartHeight: 0,
  padding: { top: 20, right: 20, bottom: 40, left: 60 },
  
  // TVOC数据缓存（用于处理分开发送的消息）
  lastTvocValue: null,
  
  // 警报相关代码已移除（新的警报只弹窗提示）

  onLoad() {
    console.log('监控页面加载');
    this.initPage();
  },

  onShow() {
    console.log('监控页面显示');
    this.initCanvas();
  },

  onHide() {
    console.log('监控页面隐藏');
    this.stopMonitoring();
  },

  // MQTT状态更新回调
  onMqttStatusUpdate(status) {
    console.log('[Monitor] MQTT状态更新:', status);
    // 可以在这里更新UI显示MQTT连接状态
  },

  // MQTT消息接收回调
  onMqttMessageReceived(message) {
    console.log('[Monitor] 收到MQTT消息:', message.type, message.subtype);
    
    // 如果是传感器数据
    if (message.type === 'sensor_data') {
      // 自动启动监控（如果还没启动）
      if (!this.data.isRunning) {
        console.log('[Monitor] 自动启动监控以显示MQTT数据');
        this.setData({
          isRunning: true,
          statusText: '接收中 (MQTT)'
        });
        app.globalData.chartConfig.isRunning = true;
      } else if (this.data.statusText === '等待数据...') {
        // 如果之前是等待状态，更新为接收中
        this.setData({
          statusText: '接收中 (MQTT)'
        });
      }
      
      // 更新图表数据
      this.updateChartWithMqttData(message.data);
    }
    // 警报消息已不在此处理，由 app.js 统一处理弹窗
  },

  // 使用MQTT数据更新图表
  updateChartWithMqttData(data) {
    console.log('[Monitor] 更新图表数据:', data);
    
    // 键名映射：支持 temp/hum (stm32/web) 和 temperature/humidity (标准格式)
    const temperature = data.temperature !== undefined ? data.temperature : 
                       (data.temp !== undefined ? data.temp : data.tem);
    const humidity = data.humidity !== undefined ? data.humidity : data.hum;
    const tvoc = data.tvoc !== undefined ? data.tvoc : data.TVOC; // 支持 tvoc 和 TVOC
    
    console.log('[Monitor] 🔍 解析结果 → temp:', temperature, 'hum:', humidity, 'tvoc:', tvoc);
    
    // 检查是否至少有一个有效数据
    const hasValidData = temperature !== undefined || humidity !== undefined || tvoc !== undefined;
    
    if (!hasValidData) {
      console.log('[Monitor] 没有有效的传感器数据，跳过更新');
      return;
    }
    
    // 判断消息类型：温湿度消息 vs TVOC独立消息
    const isTempHumMessage = (temperature !== undefined || humidity !== undefined);
    const isTvocOnlyMessage = (tvoc !== undefined && !isTempHumMessage);
    
    console.log('[Monitor] 📊 消息类型判断 → isTempHumMessage:', isTempHumMessage, 'isTvocOnlyMessage:', isTvocOnlyMessage);
    
    // ========== 🔥 优先处理TVOC数据（更新缓存）==========
    // 必须先更新lastTvocValue，后续温湿度消息才能用到最新值
    if (tvoc !== undefined) {
      const tvocValue = parseFloat(tvoc);
      const formattedValue = parseFloat(tvocValue.toFixed(1));
      
      // 🔥 过滤无效值：TVOC为0通常表示传感器未准备好
      if (tvocValue === 0) {
        console.log('[Monitor] ⚠️ TVOC值无效（=0），跳过更新，保持上次缓存值:', this.lastTvocValue);
      } else {
        // ✅ 有效TVOC值：更新缓存
        this.lastTvocValue = formattedValue;
        console.log('[Monitor] 💨 更新TVOC缓存:', formattedValue, '（消息类型:', isTvocOnlyMessage ? 'TVOC独立' : '混合消息）');
        
        // 更新显示的当前值
        this.updateSensorValue('tvoc', tvocValue);
      }
    }
    
    // ========== 温湿度消息：添加新数据点 ==========
    if (isTempHumMessage) {
      console.log('[Monitor] 🌡️ 收到温湿度消息，添加新数据点');
      
      // 添加时间标签（温湿度消息作为主时间轴）
      const now = new Date();
      const timeLabel = `${now.getHours().toString().padStart(2, '0')}:${now.getMinutes().toString().padStart(2, '0')}:${now.getSeconds().toString().padStart(2, '0')}`;
      this.chartLabels.push(timeLabel);
      
      // Push温度数据
      if (temperature !== undefined) {
        const tempValue = parseFloat(temperature);
        this.chartData.temperature.push(parseFloat(tempValue.toFixed(1)));
        this.updateSensorValue('temperature', tempValue);
      } else {
        this.chartData.temperature.push(null);
      }
      
      // Push湿度数据
      if (humidity !== undefined) {
        const humValue = parseFloat(humidity);
        this.chartData.humidity.push(parseFloat(humValue.toFixed(1)));
        this.updateSensorValue('humidity', humValue);
      } else {
        this.chartData.humidity.push(null);
      }
      
      // Push TVOC数据（使用刚刚更新的缓存值）
      if (this.lastTvocValue !== null) {
        this.chartData.tvoc.push(this.lastTvocValue);
        console.log('[Monitor] 使用TVOC缓存值:', this.lastTvocValue);
      } else {
        this.chartData.tvoc.push(null);
        console.log('[Monitor] TVOC值尚未接收，push null');
      }
      
      // 限制数据点数量
      if (this.chartLabels.length > this.maxDataPoints) {
        this.chartLabels.shift();
        this.chartData.temperature.shift();
        this.chartData.humidity.shift();
        this.chartData.tvoc.shift();
      }
      
      // 更新统计信息
      this.updateSensorStats();
      
      // 重绘图表
      this.drawChart();
      
    } else if (isTvocOnlyMessage) {
      // ========== TVOC独立消息：更新最后一个数据点 ==========
      console.log('[Monitor] 💨 收到TVOC独立消息');
      
      // 如果lastTvocValue已更新且图表有数据点，更新最后一个点
      if (this.lastTvocValue !== null && this.chartData.tvoc.length > 0) {
        this.chartData.tvoc[this.chartData.tvoc.length - 1] = this.lastTvocValue;
        console.log('[Monitor] 更新最后TVOC数据点为:', this.lastTvocValue);
        
        // 🔥 更新统计信息（包括系统状态总览的当前值）
        this.updateSensorStats();
        
        this.drawChart();
      } else {
        console.log('[Monitor] 图表还没有数据点，等待温湿度消息');
      }
    }
    
    // 处理其他传感器数据（可选）
    if (data.smoke !== undefined) {
      console.log('[Monitor] 烟雾浓度:', data.smoke);
    }
    if (data.gas !== undefined) {
      console.log('[Monitor] 气体浓度:', data.gas);
    }
  },

  // 更新单个传感器的值
  updateSensorValue(sensorName, value) {
    const sensors = this.data.sensors;
    const index = sensors.findIndex(s => s.name === sensorName);
    if (index !== -1) {
      sensors[index].currentValue = value.toFixed(1);
      this.setData({ sensors });
    }
    
    // ✅ TVOC告警检测已移至全局 app.js，避免重复弹窗
    // 监控页面不再单独处理告警，统一由全局处理
  },
  
  // ✅ TVOC告警检测已移至全局 app.js
  // 原因：确保在任何页面都能收到TVOC告警，而不仅仅是在监控页面
  // 如需页面特定的告警处理，可以监听全局的 tvocAlarmTriggered 状态
  checkTvocAlarm(tvocValue) {
    // 此方法已废弃，告警逻辑已移至 app.js 的 checkTVOCAlert() 方法
    // 保留此方法只是为了兼容性，实际不再使用
    console.log('[Monitor] TVOC告警检测已由全局 app.js 接管');
  },

  onUnload() {
    this.stopMonitoring();
    
    // 清除所有警报定时器
    Object.keys(this.alarmTimers).forEach(alarmType => {
      if (this.alarmTimers[alarmType]) {
        clearTimeout(this.alarmTimers[alarmType]);
        this.alarmTimers[alarmType] = null;
      }
    });
  },

  // 页面初始化
  initPage() {
    this.startTime = Date.now();
    
    // 从全局配置更新本地状态
    const globalConfig = app.globalData.chartConfig;
    this.setData({
      updateInterval: globalConfig.interval || 1000
    });
    
    // 初始化图表数据
    this.resetChartData();
  },

  // 初始化Canvas
  initCanvas() {
    // 获取Canvas上下文
    this.canvasContext = wx.createCanvasContext('sensorChart', this);
    
    // 获取Canvas尺寸
    const query = this.createSelectorQuery();
    query.select('.chart-canvas').boundingClientRect((rect) => {
      if (rect) {
        this.chartWidth = rect.width;
        this.chartHeight = rect.height;
        this.drawChart();
      }
    }).exec();
  },

  // 系统状态更新回调（已废弃，改用MQTT数据）
  onSystemStatusUpdate(status) {
    // 不再使用模拟数据，所有数据从 MQTT 获取
    // 该函数保留以兼容旧代码
  },

  // 开始监控
  startMonitoring() {
    if (this.data.isRunning) return;
    
    // 检查 MQTT 连接状态
    const mqttConnected = app.globalData.mqttConnected;
    if (!mqttConnected) {
      // 震动提醒
      wx.vibrateShort({
        type: 'medium',
        success: () => {
          console.log('[Monitor] MQTT未连接震动提醒已触发');
        },
        fail: (err) => {
          console.error('[Monitor] MQTT未连接震动提醒失败:', err);
        }
      });
      
      wx.showModal({
        title: '⚠️ 提示',
        content: 'MQTT 未连接，无法接收真实数据。请先在 MQTT 测试页面连接服务器。',
        showCancel: false,
        confirmColor: '#ff9800'
      });
      return;
    }
    
    this.setData({
      isRunning: true,
      statusText: '等待数据...'
    });
    
    // 更新全局配置
    app.globalData.chartConfig.isRunning = true;
    
    wx.showToast({
      title: '开始监控（等待MQTT数据）',
      icon: 'success',
      duration: 2000
    });
    
    console.log('[Monitor] 监控已启动，等待 MQTT 数据...');
  },

  // 停止监控
  stopMonitoring() {
    if (!this.data.isRunning) return;
    
    this.setData({
      isRunning: false,
      statusText: '已停止'
    });
    
    // 更新全局配置
    app.globalData.chartConfig.isRunning = false;
    
    wx.showToast({
      title: '停止监控',
      icon: 'none'
    });
    
    console.log('[Monitor] 监控已停止');
  },

  // 重置数据
  resetData() {
    wx.showModal({
      title: '重置数据',
      content: '是否清除所有图表数据？此操作不可撤销。',
      confirmText: '重置',
      cancelText: '取消',
      success: (res) => {
        if (res.confirm) {
          this.performResetData();
        }
      }
    });
  },

  // 执行数据重置
  performResetData() {
    this.stopMonitoring();
    this.resetChartData();
    this.drawChart();
    
    wx.showToast({
      title: '数据已重置',
      icon: 'success'
    });
  },

  // 重置图表数据
  resetChartData() {
    this.chartData = {
      temperature: [],
      humidity: [],
      tvoc: []
    };
    this.chartLabels = [];
    this.startTime = Date.now();
    this.lastTvocValue = null;  // 重置TVOC缓存
    
    this.setData({
      totalDataPoints: 0,
      dataTimeSpan: '0分钟'
    });
    
    this.updateSensorStats();
  },

  // 添加数据点
  addDataPoint(temperature, humidity, tvoc) {
    const currentTime = Date.now();
    const timeLabel = this.formatTime(currentTime - this.startTime);
    
    // 添加数据
    this.chartData.temperature.push(temperature);
    this.chartData.humidity.push(humidity);
    this.chartData.tvoc.push(tvoc);
    this.chartLabels.push(timeLabel);
    
    // 限制数据点数量
    if (this.chartData.temperature.length > this.maxDataPoints) {
      Object.keys(this.chartData).forEach(key => {
        this.chartData[key].shift();
      });
      this.chartLabels.shift();
    }
    
    // 更新传感器当前值
    const sensors = this.data.sensors.map(sensor => {
      if (sensor.name === 'temperature') {
        sensor.currentValue = temperature.toFixed(1);
      } else if (sensor.name === 'humidity') {
        sensor.currentValue = humidity.toFixed(1);
      } else if (sensor.name === 'tvoc') {
        sensor.currentValue = tvoc.toFixed(1);
      }
      return sensor;
    });
    
    this.setData({
      sensors: sensors,
      totalDataPoints: this.chartLabels.length,
      dataTimeSpan: this.formatTimeSpan(currentTime - this.startTime)
    });
    
    // 更新统计数据
    this.updateSensorStats();
    
    // 重绘图表
    this.drawChart();
  },

  // 更新传感器统计
  updateSensorStats() {
    const stats = this.data.sensorStats.map(stat => {
      const data = this.chartData[stat.name];
      
      if (data && data.length > 0) {
        // 过滤掉 null 值，只统计有效数据
        const validData = data.filter(val => val !== null && val !== undefined);
        
        if (validData.length > 0) {
          // 获取最后一个有效值作为当前值
          const current = validData[validData.length - 1];
          const max = Math.max(...validData);
          const min = Math.min(...validData);
          const avg = validData.reduce((sum, val) => sum + val, 0) / validData.length;
          
          return {
            ...stat,
            current: current.toFixed(1),
            max: max.toFixed(1),
            min: min.toFixed(1),
            avg: avg.toFixed(1)
          };
        }
      }
      
      return stat;
    });
    
    this.setData({
      sensorStats: stats
    });
  },

  // 绘制图表
  drawChart() {
    // 如果 canvas 还没初始化，先初始化
    if (!this.canvasContext || this.chartWidth === 0 || this.chartHeight === 0) {
      console.log('[Monitor] Canvas 未初始化，尝试初始化...');
      if (!this.canvasContext) {
        this.initCanvas();
      }
      return;
    }
    
    const ctx = this.canvasContext;
    const width = this.chartWidth;
    const height = this.chartHeight;
    const padding = this.padding;
    
    // 清空画布
    ctx.clearRect(0, 0, width, height);
    
    // 设置背景色
    ctx.setFillStyle('#2d3748');
    ctx.fillRect(0, 0, width, height);
    
    // 绘制网格
    this.drawGrid(ctx, width, height, padding);
    
    // 绘制坐标轴
    this.drawAxes(ctx, width, height, padding);
    
    // 绘制数据线条
    this.drawDataLines(ctx, width, height, padding);
    
    // 提交绘制
    ctx.draw();
  },

  // 绘制网格
  drawGrid(ctx, width, height, padding) {
    ctx.setStrokeStyle('#4a5568');
    ctx.setLineWidth(1);
    ctx.setLineDash([2, 4]);
    
    const chartWidth = width - padding.left - padding.right;
    const chartHeight = height - padding.top - padding.bottom;
    
    // 垂直网格线
    for (let i = 0; i <= 10; i++) {
      const x = padding.left + (chartWidth / 10) * i;
      ctx.beginPath();
      ctx.moveTo(x, padding.top);
      ctx.lineTo(x, height - padding.bottom);
      ctx.stroke();
    }
    
    // 水平网格线
    for (let i = 0; i <= 10; i++) {
      const y = padding.top + (chartHeight / 10) * i;
      ctx.beginPath();
      ctx.moveTo(padding.left, y);
      ctx.lineTo(width - padding.right, y);
      ctx.stroke();
    }
    
    ctx.setLineDash([]);
  },

  // 绘制坐标轴
  drawAxes(ctx, width, height, padding) {
    ctx.setStrokeStyle('#e2e8f0');
    ctx.setLineWidth(2);
    
    // X轴
    ctx.beginPath();
    ctx.moveTo(padding.left, height - padding.bottom);
    ctx.lineTo(width - padding.right, height - padding.bottom);
    ctx.stroke();
    
    // Y轴
    ctx.beginPath();
    ctx.moveTo(padding.left, padding.top);
    ctx.lineTo(padding.left, height - padding.bottom);
    ctx.stroke();
    
    // 绘制刻度标签
    this.drawAxisLabels(ctx, width, height, padding);
  },

  // 绘制坐标轴标签
  drawAxisLabels(ctx, width, height, padding) {
    ctx.setFillStyle('#a0aec0');
    ctx.setFontSize(12);
    ctx.setTextAlign('center');
    
    const chartWidth = width - padding.left - padding.right;
    const chartHeight = height - padding.top - padding.bottom;
    
    // X轴标签（时间）
    const labelCount = Math.min(5, this.chartLabels.length);
    for (let i = 0; i < labelCount; i++) {
      const x = padding.left + (chartWidth / (labelCount - 1)) * i;
      const labelIndex = Math.floor((this.chartLabels.length - 1) / (labelCount - 1) * i);
      const label = this.chartLabels[labelIndex] || '0s';
      ctx.fillText(label, x, height - padding.bottom + 20);
    }
    
    // Y轴标签（数值）
    ctx.setTextAlign('right');
    for (let i = 0; i <= 10; i++) {
      const y = height - padding.bottom - (chartHeight / 10) * i;
      const value = (i * 10).toString();
      ctx.fillText(value, padding.left - 10, y + 4);
    }
  },

  // 绘制数据线条
  drawDataLines(ctx, width, height, padding) {
    const chartWidth = width - padding.left - padding.right;
    const chartHeight = height - padding.top - padding.bottom;
    const configs = this.data.sensorConfigs;
    
    configs.forEach(config => {
      if (!config.visible) return;
      
      const data = this.chartData[config.name];
      if (!data || data.length === 0) return;
      
      ctx.setStrokeStyle(config.color);
      ctx.setLineWidth(config.width);
      
      // 设置线条样式
      if (config.styleIndex === 1) {
        ctx.setLineDash([5, 5]); // 虚线
      } else if (config.styleIndex === 2) {
        ctx.setLineDash([2, 2]); // 点线
      } else if (config.styleIndex === 3) {
        ctx.setLineDash([10, 5, 2, 5]); // 点划线
      } else {
        ctx.setLineDash([]); // 实线
      }
      
      ctx.beginPath();
      let pathStarted = false;
      
      data.forEach((value, index) => {
        // 跳过 null 值（表示该时间点没有该传感器的数据）
        if (value === null || value === undefined) {
          // 如果遇到 null，结束当前路径并绘制
          if (pathStarted) {
            ctx.stroke();
            pathStarted = false;
          }
          return;
        }
        
        const x = padding.left + (chartWidth / Math.max(data.length - 1, 1)) * index;
        const y = height - padding.bottom - (value / 100) * chartHeight;
        
        if (!pathStarted) {
          // 开始新的路径
          ctx.beginPath();
          ctx.moveTo(x, y);
          pathStarted = true;
        } else {
          ctx.lineTo(x, y);
        }
      });
      
      // 绘制最后一段路径
      if (pathStarted) {
        ctx.stroke();
      }
    });
    
    ctx.setLineDash([]);
  },

  // 更新间隔改变（仅用于显示，实际更新由MQTT数据驱动）
  onIntervalChange(e) {
    const newInterval = e.detail.value;
    this.setData({
      updateInterval: newInterval
    });
    
    console.log('[Monitor] 更新间隔设置为:', newInterval, 'ms（注意：实际更新频率由MQTT数据接收频率决定）');
  },

  // 选择传感器
  selectSensor(e) {
    const sensor = e.currentTarget.dataset.sensor;
    this.setData({
      selectedSensor: sensor
    });
  },

  // 改变颜色
  changeColor(e) {
    const { sensor, color } = e.currentTarget.dataset;
    const configs = this.data.sensorConfigs.map(config => {
      if (config.name === sensor) {
        config.color = color;
      }
      return config;
    });
    
    // 同时更新传感器显示和统计数据
    const sensors = this.data.sensors.map(s => {
      if (s.name === sensor) {
        s.color = color;
      }
      return s;
    });
    
    const stats = this.data.sensorStats.map(s => {
      if (s.name === sensor) {
        s.color = color;
      }
      return s;
    });
    
    this.setData({
      sensorConfigs: configs,
      sensors: sensors,
      sensorStats: stats
    });
    
    this.drawChart();
  },

  // 改变线条样式
  changeLineStyle(e) {
    const sensor = e.currentTarget.dataset.sensor;
    const styleIndex = e.detail.value;
    
    const configs = this.data.sensorConfigs.map(config => {
      if (config.name === sensor) {
        config.styleIndex = parseInt(styleIndex);
      }
      return config;
    });
    
    this.setData({
      sensorConfigs: configs
    });
    
    this.drawChart();
  },

  // 改变线条宽度
  changeLineWidth(e) {
    const sensor = e.currentTarget.dataset.sensor;
    const width = e.detail.value;
    
    const configs = this.data.sensorConfigs.map(config => {
      if (config.name === sensor) {
        config.width = parseInt(width);
      }
      return config;
    });
    
    this.setData({
      sensorConfigs: configs
    });
    
    this.drawChart();
  },

  // 切换传感器可见性
  toggleSensorVisibility(e) {
    const sensor = e.currentTarget.dataset.sensor;
    const visible = e.detail.checked;
    
    const configs = this.data.sensorConfigs.map(config => {
      if (config.name === sensor) {
        config.visible = visible;
      }
      return config;
    });
    
    this.setData({
      sensorConfigs: configs
    });
    
    this.drawChart();
  },

  // 导出数据
  exportData() {
    if (this.chartLabels.length === 0) {
      wx.showToast({
        title: '暂无数据可导出',
        icon: 'none'
      });
      return;
    }
    
    wx.showLoading({
      title: '生成数据中...'
    });
    
      // 生成CSV格式数据
      let csvContent = 'Time,Temperature(°C),Humidity(%),TVOC(/50mg/m³)\n';
    
    for (let i = 0; i < this.chartLabels.length; i++) {
      const time = this.chartLabels[i];
      const temp = this.chartData.temperature[i];
      const humidity = this.chartData.humidity[i];
      const tvoc = this.chartData.tvoc[i];
      
      // 处理null值：有数据显示数值，没数据显示空字符串
      const tempStr = (temp !== null && temp !== undefined) ? temp.toFixed(2) : '';
      const humStr = (humidity !== null && humidity !== undefined) ? humidity.toFixed(2) : '';
      const tvocStr = (tvoc !== null && tvoc !== undefined) ? tvoc.toFixed(2) : '';
      
      csvContent += `${time},${tempStr},${humStr},${tvocStr}\n`;
    }
    
    // 保存到本地存储
    wx.setStorageSync('sensor_data_csv', csvContent);
    
    setTimeout(() => {
      wx.hideLoading();
      wx.showToast({
        title: '数据导出成功',
        icon: 'success'
      });
    }, 1000);
  },

  // 分享数据报告
  shareData() {
    if (this.chartLabels.length === 0) {
      wx.showToast({
        title: '暂无数据可分享',
        icon: 'none'
      });
      return;
    }
    
    const report = {
      timestamp: new Date().toISOString(),
      dataPoints: this.chartLabels.length,
      timeSpan: this.data.dataTimeSpan,
      stats: this.data.sensorStats,
      summary: `数据监控报告 - 共记录${this.chartLabels.length}个数据点，时间跨度${this.data.dataTimeSpan}`
    };
    
    wx.showShareMenu({
      title: '传感器数据监控报告',
      path: '/pages/monitor/monitor',
      success: () => {
        console.log('分享成功');
      }
    });
  },

  // 图表触摸事件
  onChartTouchStart(e) {
    // 可以在这里添加图表交互逻辑
  },

  onChartTouchMove(e) {
    // 可以在这里添加图表拖拽逻辑
  },

  onChartTouchEnd(e) {
    // 可以在这里添加图表交互逻辑
  },

  /**
   * 监控窗口警报回调（由 app.js 调用）
   * @param {string} alarmType - 警报类型
   * @param {object} alarmData - 警报数据
   */
  onMonitorAlarm(alarmType, alarmData) {
    console.log('[Monitor] 收到监控窗口警报:', alarmType, alarmData);
    
    const monitorKey = alarmData.type; // temperature, humidity, tvoc
    if (!this.data.monitorAlarms[monitorKey]) {
      console.warn('[Monitor] 未知的监控键:', monitorKey);
      return;
    }
    
    // 清除之前的定时器
    if (this.data.monitorAlarms[monitorKey].timer) {
      clearTimeout(this.data.monitorAlarms[monitorKey].timer);
    }
    
    // 更新警报状态
    const newMonitorAlarms = { ...this.data.monitorAlarms };
    newMonitorAlarms[monitorKey] = {
      active: true,
      message: alarmData.message || '检测到异常',
      value: alarmData.value || '',
      icon: alarmData.icon || '⚠️',
      color: alarmData.color || '#ff0000',
      timer: null // 稍后设置
    };
    
    this.setData({
      monitorAlarms: newMonitorAlarms
    });
    
    // 设置自动清除定时器（10秒后自动清除）
    const timer = setTimeout(() => {
      this.clearMonitorAlarm(monitorKey);
    }, this.data.alarmTimeout);
    
    // 保存定时器ID
    newMonitorAlarms[monitorKey].timer = timer;
    this.setData({
      monitorAlarms: newMonitorAlarms
    });
    
    console.log(`[Monitor] 监控窗口警报已激活: ${monitorKey}, 将在 ${this.data.alarmTimeout/1000} 秒后自动清除`);
  },

  /**
   * 监控窗口警报清除回调（由 app.js 调用）
   * @param {string} alarmType - 警报类型
   * @param {string} monitorKey - 监控窗口标识
   */
  onMonitorAlarmClear(alarmType, monitorKey) {
    console.log('[Monitor] 清除监控窗口警报:', alarmType, monitorKey);
    this.clearMonitorAlarm(monitorKey);
  },

  /**
   * 清除监控窗口警报
   * @param {string} monitorKey - 监控窗口标识
   */
  clearMonitorAlarm(monitorKey) {
    if (!this.data.monitorAlarms[monitorKey]) {
      return;
    }
    
    // 清除定时器
    if (this.data.monitorAlarms[monitorKey].timer) {
      clearTimeout(this.data.monitorAlarms[monitorKey].timer);
    }
    
    // 清除警报状态
    const newMonitorAlarms = { ...this.data.monitorAlarms };
    newMonitorAlarms[monitorKey] = {
      active: false,
      message: '',
      value: '',
      icon: '',
      color: '',
      timer: null
    };
    
    this.setData({
      monitorAlarms: newMonitorAlarms
    });
    
    console.log(`[Monitor] 监控窗口警报已清除: ${monitorKey}`);
  },

  // 工具函数
  formatTime(milliseconds) {
    const seconds = Math.floor(milliseconds / 1000);
    const minutes = Math.floor(seconds / 60);
    
    if (minutes > 0) {
      return `${minutes}m${seconds % 60}s`;
    } else {
      return `${seconds}s`;
    }
  },

  formatTimeSpan(milliseconds) {
    const seconds = Math.floor(milliseconds / 1000);
    const minutes = Math.floor(seconds / 60);
    const hours = Math.floor(minutes / 60);
    
    if (hours > 0) {
      return `${hours}小时${minutes % 60}分钟`;
    } else if (minutes > 0) {
      return `${minutes}分钟`;
    } else {
      return `${seconds}秒`;
    }
  }
});
