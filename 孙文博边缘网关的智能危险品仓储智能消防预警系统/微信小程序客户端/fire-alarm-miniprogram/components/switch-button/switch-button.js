// components/switch-button/switch-button.js - 自定义开关组件逻辑

Component({
  properties: {
    // 开关状态
    checked: {
      type: Boolean,
      value: false
    },
    
    // 是否禁用
    disabled: {
      type: Boolean,
      value: false
    },
    
    // 尺寸 small/normal/large
    size: {
      type: String,
      value: 'normal'
    },
    
    // 自定义样式
    trackStyle: {
      type: String,
      value: ''
    },
    
    thumbStyle: {
      type: String,
      value: ''
    }
  },

  data: {
    // 内部状态
  },

  methods: {
    // 切换开关状态
    onToggle(e) {
      if (this.data.disabled) {
        return;
      }

      const newChecked = !this.data.checked;
      
      // 触发震动反馈
      if (newChecked) {
        wx.vibrateShort({
          type: 'light'
        });
      }
      
      // 触发change事件
      this.triggerEvent('change', {
        checked: newChecked,
        value: newChecked
      });
    }
  },

  lifetimes: {
    attached() {
      // 组件实例被放到页面节点树后执行
    },
    
    detached() {
      // 组件实例被从页面节点树移除后执行
    }
  },

  observers: {
    // 监听属性变化
    'checked': function(newChecked) {
      // 可以在这里添加状态变化的处理逻辑
    }
  }
});
