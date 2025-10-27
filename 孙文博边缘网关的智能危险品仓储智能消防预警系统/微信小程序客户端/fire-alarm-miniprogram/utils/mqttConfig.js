/**
 * MQTT配置文件
 * 包含所有MQTT相关的主题、服务器配置和命令定义
 * 基于ban07 Qt项目的MQTT实现
 */

const mqttConfig = {
  // MQTT服务器配置
  server: {
    // ✅ 阿里云MQTT服务器（已测试，延迟18-28ms，非常快！）
    // 测试结果: ping ✅ | TCP 1883 ✅ | WebSocket 8083 ✅
    // 📋 配置参考：WebSocket客户端测试工具
    host: '120.55.7.128',    // 阿里云服务器
    port: 8083,              // WebSocket端口（非加密ws://）
    path: '/mqtt',           // WebSocket路径
    
    // 客户端配置
    host: '120.55.7.128',    // 阿里云服务器（之前用 broker.emqx.io 被网络阻止）
    clientId: 'FireAlarmMiniProgram_' + Math.random().toString(16).substr(2, 8),
    // clientId: 'emqx_OTE4NT', // 客户端ID（与测试工具保持一致）
    username: '',            // 用户名（空）
    password: '',            // 密码（空）
    
    // 连接选项
    keepalive: 60,           // 心跳间隔(秒)
    clean: true,             // Clean Start（清除会话）
    // 注意：当前实现使用 MQTT 3.1.1 协议（wxMqtt.js），与 EMQX 服务器完全兼容
    reconnectPeriod: 1000,   // 重连间隔(毫秒)
    connectTimeout: 30000,   // 连接超时(毫秒)
  },

  // MQTT主题定义（基于Qt项目）
  topics: {
    // 传感器数据主题
    SENSOR_DATA: 'home/sensor/data',
    
    // 控制命令主题
    CONTROL_COMMAND: 'home/control/command',
    
    // 系统状态主题
    STATUS: 'home/status',
    
    // 警报主题
    ALARM_SMOKE: 'home/alarm/smoke',               // 烟雾警报
    ALARM_GAS: 'home/alarm/gas',                   // 气体警报
    ALARM_TVOC: 'home/alarm/tvoc',                 // TVOC警报
    ALARM_GAS_LEAK: 'home/alarm/gas_leak',         // 气体泄漏警报
    ALARM_TEMPERATURE: 'home/alarm/temperature',   // 温度警报
    ALARM_HUMIDITY: 'home/alarm/humidity',         // 湿度警报
    
    // 通配订阅模式
    SUBSCRIBE_PATTERN: 'home/+/data',
    
    // 测试主题
    TEST1: 'test1',
    TEST2: 'test2',
    LINUX: 'linux',
  },

  // 控制命令定义（基于Qt项目的10个控制开关）
  commands: {
    // 一级响应 (Level 1)
    level1: {
      // 警报灯控制
      ALARM_LIGHT: {
        key: 'open_alarm_light',
        name: '警报灯',
        description: '开启/关闭警报灯',
        values: {
          ON: true,
          OFF: false
        }
      },
      // 上传警报
      UPLOAD_ALARM: {
        key: 'upload_alarm',
        name: '上传警报',
        description: '开启/关闭上传警报功能',
        values: {
          ON: true,
          OFF: false
        }
      }
    },

    // 二级响应 (Level 2)
    level2: {
      // 关闭通风
      CLOSE_VENTILATION: {
        key: 'close_ventilation',
        name: '关闭通风',
        description: '关闭通风系统',
        values: {
          ON: true,
          OFF: false
        }
      },
      // 关闭输送管道
      CLOSE_PIPELINE: {
        key: 'close_pipeline',
        name: '关闭输送管道',
        description: '关闭输送管道',
        values: {
          ON: true,
          OFF: false
        }
      },
      // 二级响应报警
      SECONDARY_ALARM: {
        key: 'open_secondary_alarm',
        name: '二级响应报警',
        description: '开启二级响应报警',
        values: {
          ON: true,
          OFF: false
        }
      },
      // 灭火器
      FIRE_EXTINGUISHER: {
        key: 'open_fire_extinguisher',
        name: '灭火器',
        description: '开启/关闭灭火器',
        values: {
          ON: true,
          OFF: false
        }
      }
    },

    // 三级响应 (Level 3)
    level3: {
      // 三级报警器
      TERTIARY_ALARM: {
        key: 'open_tertiary_alarm',
        name: '三级报警器',
        description: '开启三级报警器',
        values: {
          ON: true,
          OFF: false
        }
      },
      // 三级报警灯
      TERTIARY_LIGHT: {
        key: 'open_tertiary_light',
        name: '三级报警灯',
        description: '开启三级报警灯',
        values: {
          ON: true,
          OFF: false
        }
      },
      // 警报震动
      ALARM_VIBRATION: {
        key: 'open_alarm_vibration',
        name: '警报震动',
        description: '开启警报震动',
        values: {
          ON: true,
          OFF: false
        }
      },
      // 加大灭火器
      INCREASE_EXTINGUISHER: {
        key: 'increase_fire_extinguisher',
        name: '加大灭火器',
        description: '增强灭火器功率',
        values: {
          ON: true,
          OFF: false
        }
      }
    }
  },

  // 传感器数据格式定义
  sensorDataFormat: {
    timestamp: 'ISO8601字符串',
    temperature: '温度(℃)',
    humidity: '湿度(%)',
    smoke: '烟雾浓度',
    gas: '气体浓度',
    device_id: '设备ID'
  },

  // 烟雾警报状态
  smokeAlarmStatus: {
    DETECTED: 'detected',  // 检测到烟雾
    CLEAN: 'clean'         // 正常/清除
  },

  // 消息质量等级 (QoS)
  qos: {
    AT_MOST_ONCE: 0,   // 最多一次
    AT_LEAST_ONCE: 1,  // 至少一次
    EXACTLY_ONCE: 2    // 恰好一次
  },

  // 默认QoS设置
  defaultQoS: 1,

  // 自动重连配置
  autoReconnect: true,
  maxReconnectAttempts: 10,
  reconnectDelay: 3000,

  // 消息保留
  retain: false,

  // 日志配置
  enableLog: true,
  logLevel: 'debug' // debug, info, warn, error
};

/**
 * 获取所有订阅主题列表
 * @returns {Array} 主题列表
 */
mqttConfig.getSubscribeTopics = function() {
  return [
    this.topics.SENSOR_DATA,
    this.topics.CONTROL_COMMAND,
    this.topics.STATUS,
    this.topics.ALARM_SMOKE,        // 烟雾警报
    this.topics.ALARM_GAS,          // 气体警报
    this.topics.ALARM_TVOC,         // TVOC警报
    this.topics.ALARM_GAS_LEAK,
    this.topics.ALARM_TEMPERATURE,
    this.topics.ALARM_HUMIDITY,
    this.topics.SUBSCRIBE_PATTERN,
    this.topics.TEST1,
    this.topics.TEST2,
    this.topics.LINUX
  ];
};

/**
 * 根据命令键获取命令配置
 * @param {string} commandKey - 命令键名
 * @returns {object|null} 命令配置对象
 */
mqttConfig.getCommandByKey = function(commandKey) {
  for (let level in this.commands) {
    for (let cmd in this.commands[level]) {
      if (this.commands[level][cmd].key === commandKey) {
        return this.commands[level][cmd];
      }
    }
  }
  return null;
};

/**
 * 创建控制命令JSON对象
 * @param {string} commandKey - 命令键
 * @param {boolean} value - 命令值
 * @returns {object} JSON命令对象
 */
mqttConfig.createControlCommand = function(commandKey, value) {
  const command = {};
  command[commandKey] = value;
  return command;
};

/**
 * 创建传感器数据JSON对象
 * @param {object} data - 传感器数据
 * @returns {object} JSON数据对象
 */
mqttConfig.createSensorData = function(data) {
  return {
    timestamp: data.timestamp || new Date().toISOString(),
    temperature: data.temperature || 0,
    humidity: data.humidity || 0,
    smoke: data.smoke || 0,
    gas: data.gas || 0,
    device_id: data.device_id || this.server.clientId
  };
};

/**
 * 创建烟雾警报消息
 * @param {string} status - 警报状态 (detected/clean)
 * @returns {object} JSON警报对象
 */
mqttConfig.createSmokeAlarm = function(status) {
  return {
    smoke: status
  };
};

/**
 * 解析接收到的MQTT消息
 * @param {string} topic - 主题
 * @param {string} message - 消息内容
 * @returns {object} 解析后的消息对象
 */
mqttConfig.parseMessage = function(topic, message) {
  const result = {
    topic: topic,
    raw: message,
    type: 'unknown',
    data: null
  };

  try {
    // 尝试解析JSON
    result.data = JSON.parse(message);

    // 根据主题判断消息类型
    if (topic.includes('sensor') || topic.includes('data')) {
      result.type = 'sensor_data';
    } else if (topic.includes('control') || topic.includes('command')) {
      result.type = 'control_command';
    } else if (topic.includes('alarm')) {
      result.type = 'alarm';
      // 判断警报子类型（从主题中提取）
      if (topic.includes('smoke')) {
        result.subtype = 'smoke_alarm';
      } else if (topic.includes('gas_leak')) {
        result.subtype = 'gas_leak';
      } else if (topic.includes('temperature')) {
        result.subtype = 'temperature';
      } else if (topic.includes('humidity')) {
        result.subtype = 'humidity';
      } else if (topic.includes('gas')) {
        result.subtype = 'gas_alarm';
      } else if (topic.includes('tvoc')) {
        result.subtype = 'tvoc_alarm';
      }
    } else if (topic === this.topics.STATUS) {
      result.type = 'status';
    } else {
      result.type = 'other';
    }
  } catch (e) {
    // 不是JSON格式，保持原始消息
    result.data = message;
    result.type = 'plain_text';
  }

  return result;
};

module.exports = mqttConfig;

