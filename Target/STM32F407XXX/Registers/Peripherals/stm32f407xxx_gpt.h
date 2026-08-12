#ifndef __STM32F407XXX_GPT_H
#define __STM32F407XXX_GPT_H

#include "stm32f407xxx.h"

/* ============================================================
 * TIMx_CR1
 * Control Register 1
 * ============================================================
 */
#define TIM_CR1_CEN                     (1U << 0)
#define TIM_CR1_UDIS                    (1U << 1)
#define TIM_CR1_URS                     (1U << 2)
#define TIM_CR1_OPM                     (1U << 3)
#define TIM_CR1_DIR                     (1U << 4)
#define TIM_CR1_CMS                     (0x3U << 5)
#define TIM_CR1_ARPE                    (1U << 7)
#define TIM_CR1_CKD                     (0x3U << 8)

#define TIM_CR1_CEN_Pos                 0U
#define TIM_CR1_UDIS_Pos                1U
#define TIM_CR1_URS_Pos                 2U
#define TIM_CR1_OPM_Pos                 3U
#define TIM_CR1_DIR_Pos                 4U
#define TIM_CR1_CMS_Pos                 5U
#define TIM_CR1_ARPE_Pos                7U
#define TIM_CR1_CKD_Pos                 8U

/* ============================================================
 * TIMx_DIER
 * DMA/Interrupt Enable Register
 * ============================================================
 */
#define TIM_DIER_UIE                    (1U << 0)
#define TIM_DIER_CC1IE                  (1U << 1)
#define TIM_DIER_CC2IE                  (1U << 2)
#define TIM_DIER_CC3IE                  (1U << 3)
#define TIM_DIER_CC4IE                  (1U << 4)
#define TIM_DIER_TIE                    (1U << 6)
#define TIM_DIER_UDE                    (1U << 8)
#define TIM_DIER_CC1DE                  (1U << 9)
#define TIM_DIER_CC2DE                  (1U << 10)
#define TIM_DIER_CC3DE                  (1U << 11)
#define TIM_DIER_CC4DE                  (1U << 12)

/* ============================================================
 * TIMx_SR
 * Status Register
 * ============================================================
 */
#define TIM_SR_UIF                      (1U << 0)
#define TIM_SR_CC1IF                    (1U << 1)
#define TIM_SR_CC2IF                    (1U << 2)
#define TIM_SR_CC3IF                    (1U << 3)
#define TIM_SR_CC4IF                    (1U << 4)
#define TIM_SR_TIF                      (1U << 6)
#define TIM_SR_CC1OF                    (1U << 9)
#define TIM_SR_CC2OF                    (1U << 10)
#define TIM_SR_CC3OF                    (1U << 11)
#define TIM_SR_CC4OF                    (1U << 12)

/* ============================================================
 * TIMx_EGR
 * Event Generation Register
 * ============================================================
 */
#define TIM_EGR_UG                      (1U << 0)
#define TIM_EGR_CC1G                    (1U << 1)
#define TIM_EGR_CC2G                    (1U << 2)
#define TIM_EGR_CC3G                    (1U << 3)
#define TIM_EGR_CC4G                    (1U << 4)
#define TIM_EGR_TG                      (1U << 6)

/* ============================================================
 * TIMx_CCMR1
 * Capture/Compare Mode Register 1
 * ============================================================
 */
#define TIM_CCMR1_CC1S                  (0x3U << 0)
#define TIM_CCMR1_OC1FE                 (1U << 2)
#define TIM_CCMR1_OC1PE                 (1U << 3)
#define TIM_CCMR1_OC1M                  (0x7U << 4)

#define TIM_CCMR1_CC2S                  (0x3U << 8)
#define TIM_CCMR1_OC2FE                 (1U << 10)
#define TIM_CCMR1_OC2PE                 (1U << 11)
#define TIM_CCMR1_OC2M                  (0x7U << 12)

/* ============================================================
 * TIMx_CCMR2
 * Capture/Compare Mode Register 2
 * ============================================================
 */
#define TIM_CCMR2_CC3S                  (0x3U << 0)
#define TIM_CCMR2_OC3FE                 (1U << 2)
#define TIM_CCMR2_OC3PE                 (1U << 3)
#define TIM_CCMR2_OC3M                  (0x7U << 4)

#define TIM_CCMR2_CC4S                  (0x3U << 8)
#define TIM_CCMR2_OC4FE                 (1U << 10)
#define TIM_CCMR2_OC4PE                 (1U << 11)
#define TIM_CCMR2_OC4M                  (0x7U << 12)

/* ============================================================
 * TIMx_CCER
 * Capture/Compare Enable Register
 * ============================================================
 */
#define TIM_CCER_CC1E                   (1U << 0)
#define TIM_CCER_CC1P                   (1U << 1)

#define TIM_CCER_CC2E                   (1U << 4)
#define TIM_CCER_CC2P                   (1U << 5)

#define TIM_CCER_CC3E                   (1U << 8)
#define TIM_CCER_CC3P                   (1U << 9)

#define TIM_CCER_CC4E                   (1U << 12)
#define TIM_CCER_CC4P                   (1U << 13)

/* ============================================================
 * TIMx_CNT
 * Counter Register
 * ============================================================
 */
#define TIM_CNT_CNT                     (0xFFFFFFFFU)

/* ============================================================
 * TIMx_PSC
 * Prescaler Register
 * ============================================================
 */
#define TIM_PSC_PSC                     (0xFFFFU)

/* ============================================================
 * TIMx_ARR
 * Auto Reload Register
 * ============================================================
 */
#define TIM_ARR_ARR                     (0xFFFFFFFFU)

/* ============================================================
 * TIMx_CCR1
 * Capture Compare Register 1
 * ============================================================
 */
#define TIM_CCR1_CCR1                   (0xFFFFFFFFU)

/* ============================================================
 * TIMx_CCR2
 * ============================================================
 */
#define TIM_CCR2_CCR2                   (0xFFFFFFFFU)

/* ============================================================
 * TIMx_CCR3
 * ============================================================
 */
#define TIM_CCR3_CCR3                   (0xFFFFFFFFU)

/* ============================================================
 * TIMx_CCR4
 * ============================================================
 */
#define TIM_CCR4_CCR4                   (0xFFFFFFFFU)


#endif