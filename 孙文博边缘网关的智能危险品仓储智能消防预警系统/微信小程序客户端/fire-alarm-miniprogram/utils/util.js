// utils/util.js - 小程序工具函数

/**
 * 格式化时间
 * @param {Date} date - 日期对象
 * @param {string} format - 格式化字符串，如 'YYYY-MM-DD HH:mm:ss'
 * @returns {string} 格式化后的时间字符串
 */
const formatTime = (date, format = 'YYYY-MM-DD HH:mm:ss') => {
  const year = date.getFullYear()
  const month = date.getMonth() + 1
  const day = date.getDate()
  const hour = date.getHours()
  const minute = date.getMinutes()
  const second = date.getSeconds()

  return format
    .replace('YYYY', year)
    .replace('MM', month.toString().padStart(2, '0'))
    .replace('DD', day.toString().padStart(2, '0'))
    .replace('HH', hour.toString().padStart(2, '0'))
    .replace('mm', minute.toString().padStart(2, '0'))
    .replace('ss', second.toString().padStart(2, '0'))
}

/**
 * 防抖函数
 * @param {Function} func - 要防抖的函数
 * @param {number} delay - 延迟时间(ms)
 * @returns {Function} 防抖后的函数
 */
const debounce = (func, delay) => {
  let timer = null
  return function (...args) {
    if (timer) clearTimeout(timer)
    timer = setTimeout(() => {
      func.apply(this, args)
    }, delay)
  }
}

/**
 * 节流函数
 * @param {Function} func - 要节流的函数
 * @param {number} delay - 延迟时间(ms)
 * @returns {Function} 节流后的函数
 */
const throttle = (func, delay) => {
  let timer = null
  return function (...args) {
    if (timer) return
    timer = setTimeout(() => {
      func.apply(this, args)
      timer = null
    }, delay)
  }
}

/**
 * 深拷贝对象
 * @param {any} obj - 要拷贝的对象
 * @returns {any} 拷贝后的对象
 */
const deepClone = (obj) => {
  if (obj === null || typeof obj !== 'object') return obj
  if (obj instanceof Date) return new Date(obj)
  if (obj instanceof Array) return obj.map(item => deepClone(item))
  if (typeof obj === 'object') {
    const clonedObj = {}
    for (const key in obj) {
      if (obj.hasOwnProperty(key)) {
        clonedObj[key] = deepClone(obj[key])
      }
    }
    return clonedObj
  }
}

/**
 * 生成随机ID
 * @param {number} length - ID长度
 * @returns {string} 随机ID
 */
const generateId = (length = 8) => {
  const chars = 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789'
  let result = ''
  for (let i = 0; i < length; i++) {
    result += chars.charAt(Math.floor(Math.random() * chars.length))
  }
  return result
}

/**
 * 显示加载提示
 * @param {string} title - 提示文本
 */
const showLoading = (title = '加载中...') => {
  wx.showLoading({
    title,
    mask: true
  })
}

/**
 * 隐藏加载提示
 */
const hideLoading = () => {
  wx.hideLoading()
}

/**
 * 显示成功提示
 * @param {string} title - 提示文本
 * @param {number} duration - 持续时间
 */
const showSuccess = (title, duration = 2000) => {
  wx.showToast({
    title,
    icon: 'success',
    duration
  })
}

/**
 * 显示错误提示
 * @param {string} title - 提示文本
 * @param {number} duration - 持续时间
 */
const showError = (title, duration = 2000) => {
  wx.showToast({
    title,
    icon: 'error',
    duration
  })
}

/**
 * 显示普通提示
 * @param {string} title - 提示文本
 * @param {number} duration - 持续时间
 */
const showToast = (title, duration = 2000) => {
  wx.showToast({
    title,
    icon: 'none',
    duration
  })
}

/**
 * 显示确认对话框
 * @param {string} title - 标题
 * @param {string} content - 内容
 * @param {Function} onConfirm - 确认回调
 * @param {Function} onCancel - 取消回调
 */
const showModal = (title, content, onConfirm, onCancel) => {
  wx.showModal({
    title,
    content,
    success: (res) => {
      if (res.confirm && onConfirm) {
        onConfirm()
      } else if (res.cancel && onCancel) {
        onCancel()
      }
    }
  })
}

/**
 * 数值范围约束
 * @param {number} value - 值
 * @param {number} min - 最小值
 * @param {number} max - 最大值
 * @returns {number} 约束后的值
 */
const clamp = (value, min, max) => {
  return Math.min(Math.max(value, min), max)
}

/**
 * 数值映射
 * @param {number} value - 输入值
 * @param {number} inMin - 输入最小值
 * @param {number} inMax - 输入最大值
 * @param {number} outMin - 输出最小值
 * @param {number} outMax - 输出最大值
 * @returns {number} 映射后的值
 */
const mapValue = (value, inMin, inMax, outMin, outMax) => {
  return (value - inMin) * (outMax - outMin) / (inMax - inMin) + outMin
}

/**
 * 颜色十六进制转RGB
 * @param {string} hex - 十六进制颜色值
 * @returns {object} RGB对象 {r, g, b}
 */
const hexToRgb = (hex) => {
  const result = /^#?([a-f\d]{2})([a-f\d]{2})([a-f\d]{2})$/i.exec(hex)
  return result ? {
    r: parseInt(result[1], 16),
    g: parseInt(result[2], 16),
    b: parseInt(result[3], 16)
  } : null
}

/**
 * RGB转十六进制颜色
 * @param {number} r - 红色分量
 * @param {number} g - 绿色分量
 * @param {number} b - 蓝色分量
 * @returns {string} 十六进制颜色值
 */
const rgbToHex = (r, g, b) => {
  return "#" + ((1 << 24) + (r << 16) + (g << 8) + b).toString(16).slice(1)
}

/**
 * 获取设备信息
 * @returns {Promise} 设备信息
 */
const getSystemInfo = () => {
  return new Promise((resolve) => {
    wx.getSystemInfo({
      success: resolve
    })
  })
}

/**
 * 存储数据到本地
 * @param {string} key - 键名
 * @param {any} data - 数据
 */
const setStorage = (key, data) => {
  try {
    wx.setStorageSync(key, data)
  } catch (error) {
    console.error('存储失败:', error)
  }
}

/**
 * 从本地获取数据
 * @param {string} key - 键名
 * @param {any} defaultValue - 默认值
 * @returns {any} 存储的数据
 */
const getStorage = (key, defaultValue = null) => {
  try {
    return wx.getStorageSync(key) || defaultValue
  } catch (error) {
    console.error('读取失败:', error)
    return defaultValue
  }
}

/**
 * 删除本地数据
 * @param {string} key - 键名
 */
const removeStorage = (key) => {
  try {
    wx.removeStorageSync(key)
  } catch (error) {
    console.error('删除失败:', error)
  }
}

/**
 * 清空所有本地数据
 */
const clearStorage = () => {
  try {
    wx.clearStorageSync()
  } catch (error) {
    console.error('清空失败:', error)
  }
}

/**
 * 网络请求封装
 * @param {object} options - 请求配置
 * @returns {Promise} 请求结果
 */
const request = (options) => {
  return new Promise((resolve, reject) => {
    wx.request({
      ...options,
      success: (res) => {
        if (res.statusCode === 200) {
          resolve(res.data)
        } else {
          reject(new Error(`请求失败: ${res.statusCode}`))
        }
      },
      fail: reject
    })
  })
}

// 导出工具函数
module.exports = {
  formatTime,
  debounce,
  throttle,
  deepClone,
  generateId,
  showLoading,
  hideLoading,
  showSuccess,
  showError,
  showToast,
  showModal,
  clamp,
  mapValue,
  hexToRgb,
  rgbToHex,
  getSystemInfo,
  setStorage,
  getStorage,
  removeStorage,
  clearStorage,
  request
}
