<script setup lang="ts">
import { useNav, useSlideContext } from '@slidev/client'
import { computed } from 'vue'

const { $frontmatter: meta, $slidev, $renderContext } = useSlideContext()
const { currentSlideNo, clicks, isPresenter, isPrintMode } = useNav()
const logo = import.meta.env.BASE_URL + 'lab_logo_trans.png'
const isEnglish = $slidev.themeConfigs.lang === 'en'

// 2 つのデッキは別々のアプリ。同じ番号・クリック段階を指す URL へ移動する。
const otherUrl = computed(() => {
  // 英語版は GitHub Pages の深いリンクに対応するため hash ルーター。
  const path = `${isPresenter.value ? 'presenter/' : ''}${currentSlideNo.value}?clicks=${clicks.value}`
  const base = import.meta.env.DEV
    ? `${location.protocol}//${location.hostname}:${isEnglish ? 3030 : 3031}/`
    : import.meta.env.BASE_URL.replace(isEnglish ? /en\/$/ : /$/, '')
  if (isEnglish) return base + path
  return `${base}${import.meta.env.DEV ? '' : 'en/'}#/${path}`
})
const showSwitch = computed(() => !isPrintMode.value && ['slide', 'presenter'].includes($renderContext.value))
</script>

<template>
  <img class="lab-logo" :src="logo" :alt="isEnglish ? 'Laboratory logo' : '研究室ロゴ'">
  <span v-if="['qa', 'end', 'statement'].includes(meta.layout)" class="chapter">{{ meta.eyebrow }}</span>
  <SwissKeyMessage v-if="meta.takeaway" class="lesson">{{ meta.takeaway }}</SwissKeyMessage>
  <nav v-if="showSwitch" class="lang-switch" aria-label="Language">
    <component :is="isEnglish ? 'a' : 'span'" :href="isEnglish ? otherUrl : undefined" :aria-current="isEnglish ? undefined : 'true'" lang="ja">日本語</component>
    <component :is="isEnglish ? 'span' : 'a'" :href="isEnglish ? undefined : otherUrl" :aria-current="isEnglish ? 'true' : undefined" lang="en">English</component>
  </nav>
  <span v-if="meta.layout !== 'cover'" class="page-number"><SlideCurrentNo /></span>
</template>

<style scoped>
.lab-logo, .chapter, .page-number, .lang-switch { position: absolute }
.lab-logo { top: -9px; right: 48px; width: 244px; height: auto }
.chapter { top: 24px; left: 48px; font: 700 15px var(--swiss-font-body); letter-spacing: .14em }
.page-number { right: 48px; bottom: 16px; font: 700 17px/1.3 var(--swiss-font-body); font-variant-numeric: tabular-nums }
.lang-switch { right: 88px; bottom: 16px; z-index: 10; display: flex; font: 400 11px/1.3 var(--swiss-font-body); opacity: .55 }
.lang-switch:hover, .lang-switch:focus-within { opacity: 1 }
.lang-switch > * { padding: 3px 5px; color: #77717f; border: 0; text-decoration: none }
.lang-switch > [aria-current] { color: #35313b; font-weight: 700 }
.lang-switch > a:hover { color: #6333CC }
</style>
