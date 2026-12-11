#pragma once

// Auto-generated RandomForest (40 trees) — active when ML_MODE == 1
// Features: temp_c, humidity_pct, mq_filtered, light_raw, ir_level, thi

#define EDGE_MODEL_READY 1

static void eval_tree_0(const float f[6], float scores[3]) {
  if (f[2] <= 2084.500000f) { // mq_filtered
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[5] <= 92.173000f) { // thi
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_1(const float f[6], float scores[3]) {
  if (f[5] <= 92.173000f) { // thi
    if (f[2] <= 2084.500000f) { // mq_filtered
      scores[0] += 0.000000f;
      scores[1] += 1.000000f;
      scores[2] += 0.000000f;
    } else {
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    }
  } else {
    scores[0] += 1.000000f;
    scores[1] += 0.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_2(const float f[6], float scores[3]) {
  if (f[4] <= 0.500000f) { // ir_level
    if (f[5] <= 92.741001f) { // thi
      if (f[1] <= 61.099998f) { // humidity_pct
        scores[0] += 0.000000f;
        scores[1] += 1.000000f;
        scores[2] += 0.000000f;
      } else {
        scores[0] += 0.000000f;
        scores[1] += 0.000000f;
        scores[2] += 1.000000f;
      }
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  } else {
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_3(const float f[6], float scores[3]) {
  if (f[5] <= 92.316502f) { // thi
    if (f[0] <= 30.500000f) { // temp_c
      scores[0] += 0.000000f;
      scores[1] += 1.000000f;
      scores[2] += 0.000000f;
    } else {
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    }
  } else {
    scores[0] += 1.000000f;
    scores[1] += 0.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_4(const float f[6], float scores[3]) {
  if (f[5] <= 92.173000f) { // thi
    if (f[4] <= 0.500000f) { // ir_level
      if (f[2] <= 2082.000000f) { // mq_filtered
        scores[0] += 0.000000f;
        scores[1] += 1.000000f;
        scores[2] += 0.000000f;
      } else {
        scores[0] += 0.000000f;
        scores[1] += 0.000000f;
        scores[2] += 1.000000f;
      }
    } else {
      scores[0] += 0.000000f;
      scores[1] += 1.000000f;
      scores[2] += 0.000000f;
    }
  } else {
    scores[0] += 1.000000f;
    scores[1] += 0.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_5(const float f[6], float scores[3]) {
  if (f[1] <= 61.449999f) { // humidity_pct
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[5] <= 92.316502f) { // thi
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_6(const float f[6], float scores[3]) {
  if (f[2] <= 2084.500000f) { // mq_filtered
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[1] <= 95.649998f) { // humidity_pct
      if (f[5] <= 92.316502f) { // thi
        scores[0] += 0.000000f;
        scores[1] += 0.000000f;
        scores[2] += 1.000000f;
      } else {
        scores[0] += 1.000000f;
        scores[1] += 0.000000f;
        scores[2] += 0.000000f;
      }
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_7(const float f[6], float scores[3]) {
  if (f[0] <= 34.350000f) { // temp_c
    if (f[2] <= 2084.500000f) { // mq_filtered
      scores[0] += 0.000000f;
      scores[1] += 1.000000f;
      scores[2] += 0.000000f;
    } else {
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    }
  } else {
    scores[0] += 1.000000f;
    scores[1] += 0.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_8(const float f[6], float scores[3]) {
  if (f[2] <= 2084.000000f) { // mq_filtered
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[1] <= 95.750000f) { // humidity_pct
      if (f[5] <= 92.316502f) { // thi
        scores[0] += 0.000000f;
        scores[1] += 0.000000f;
        scores[2] += 1.000000f;
      } else {
        scores[0] += 1.000000f;
        scores[1] += 0.000000f;
        scores[2] += 0.000000f;
      }
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_9(const float f[6], float scores[3]) {
  if (f[5] <= 80.877499f) { // thi
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[5] <= 92.347500f) { // thi
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_10(const float f[6], float scores[3]) {
  if (f[0] <= 30.500000f) { // temp_c
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[0] <= 34.350000f) { // temp_c
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_11(const float f[6], float scores[3]) {
  if (f[5] <= 80.877499f) { // thi
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[0] <= 34.350000f) { // temp_c
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_12(const float f[6], float scores[3]) {
  if (f[2] <= 2084.500000f) { // mq_filtered
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[1] <= 95.649998f) { // humidity_pct
      if (f[5] <= 92.347500f) { // thi
        scores[0] += 0.000000f;
        scores[1] += 0.000000f;
        scores[2] += 1.000000f;
      } else {
        scores[0] += 1.000000f;
        scores[1] += 0.000000f;
        scores[2] += 0.000000f;
      }
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_13(const float f[6], float scores[3]) {
  if (f[2] <= 2084.500000f) { // mq_filtered
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[0] <= 34.350000f) { // temp_c
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_14(const float f[6], float scores[3]) {
  if (f[1] <= 61.449999f) { // humidity_pct
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[5] <= 92.316502f) { // thi
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_15(const float f[6], float scores[3]) {
  if (f[0] <= 30.500000f) { // temp_c
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[0] <= 34.350000f) { // temp_c
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_16(const float f[6], float scores[3]) {
  if (f[4] <= 0.500000f) { // ir_level
    if (f[5] <= 92.173000f) { // thi
      if (f[1] <= 61.099998f) { // humidity_pct
        scores[0] += 0.000000f;
        scores[1] += 1.000000f;
        scores[2] += 0.000000f;
      } else {
        scores[0] += 0.000000f;
        scores[1] += 0.000000f;
        scores[2] += 1.000000f;
      }
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  } else {
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_17(const float f[6], float scores[3]) {
  if (f[0] <= 34.350000f) { // temp_c
    if (f[0] <= 30.500000f) { // temp_c
      scores[0] += 0.000000f;
      scores[1] += 1.000000f;
      scores[2] += 0.000000f;
    } else {
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    }
  } else {
    scores[0] += 1.000000f;
    scores[1] += 0.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_18(const float f[6], float scores[3]) {
  if (f[4] <= 0.500000f) { // ir_level
    if (f[2] <= 2082.500000f) { // mq_filtered
      scores[0] += 0.000000f;
      scores[1] += 1.000000f;
      scores[2] += 0.000000f;
    } else {
      if (f[0] <= 34.400000f) { // temp_c
        scores[0] += 0.000000f;
        scores[1] += 0.000000f;
        scores[2] += 1.000000f;
      } else {
        scores[0] += 1.000000f;
        scores[1] += 0.000000f;
        scores[2] += 0.000000f;
      }
    }
  } else {
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_19(const float f[6], float scores[3]) {
  if (f[2] <= 2085.500000f) { // mq_filtered
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[0] <= 34.350000f) { // temp_c
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_20(const float f[6], float scores[3]) {
  if (f[0] <= 34.350000f) { // temp_c
    if (f[1] <= 61.449999f) { // humidity_pct
      scores[0] += 0.000000f;
      scores[1] += 1.000000f;
      scores[2] += 0.000000f;
    } else {
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    }
  } else {
    scores[0] += 1.000000f;
    scores[1] += 0.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_21(const float f[6], float scores[3]) {
  if (f[4] <= 0.500000f) { // ir_level
    if (f[1] <= 95.750000f) { // humidity_pct
      if (f[0] <= 30.500000f) { // temp_c
        scores[0] += 0.000000f;
        scores[1] += 1.000000f;
        scores[2] += 0.000000f;
      } else {
        if (f[5] <= 92.316502f) { // thi
          scores[0] += 0.000000f;
          scores[1] += 0.000000f;
          scores[2] += 1.000000f;
        } else {
          scores[0] += 1.000000f;
          scores[1] += 0.000000f;
          scores[2] += 0.000000f;
        }
      }
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  } else {
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_22(const float f[6], float scores[3]) {
  if (f[0] <= 30.500000f) { // temp_c
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[1] <= 95.750000f) { // humidity_pct
      if (f[0] <= 34.449999f) { // temp_c
        scores[0] += 0.000000f;
        scores[1] += 0.000000f;
        scores[2] += 1.000000f;
      } else {
        scores[0] += 1.000000f;
        scores[1] += 0.000000f;
        scores[2] += 0.000000f;
      }
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_23(const float f[6], float scores[3]) {
  if (f[1] <= 61.250000f) { // humidity_pct
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[5] <= 92.316502f) { // thi
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_24(const float f[6], float scores[3]) {
  if (f[1] <= 61.449999f) { // humidity_pct
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[5] <= 92.173000f) { // thi
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_25(const float f[6], float scores[3]) {
  if (f[0] <= 30.500000f) { // temp_c
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[5] <= 92.173000f) { // thi
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_26(const float f[6], float scores[3]) {
  if (f[5] <= 92.316502f) { // thi
    if (f[1] <= 61.449999f) { // humidity_pct
      scores[0] += 0.000000f;
      scores[1] += 1.000000f;
      scores[2] += 0.000000f;
    } else {
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    }
  } else {
    scores[0] += 1.000000f;
    scores[1] += 0.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_27(const float f[6], float scores[3]) {
  if (f[4] <= 0.500000f) { // ir_level
    if (f[0] <= 34.350000f) { // temp_c
      if (f[2] <= 2084.500000f) { // mq_filtered
        scores[0] += 0.000000f;
        scores[1] += 1.000000f;
        scores[2] += 0.000000f;
      } else {
        scores[0] += 0.000000f;
        scores[1] += 0.000000f;
        scores[2] += 1.000000f;
      }
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  } else {
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_28(const float f[6], float scores[3]) {
  if (f[1] <= 61.449999f) { // humidity_pct
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[5] <= 92.163502f) { // thi
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_29(const float f[6], float scores[3]) {
  if (f[4] <= 0.500000f) { // ir_level
    if (f[1] <= 95.649998f) { // humidity_pct
      if (f[5] <= 80.877499f) { // thi
        scores[0] += 0.000000f;
        scores[1] += 1.000000f;
        scores[2] += 0.000000f;
      } else {
        if (f[0] <= 34.350000f) { // temp_c
          scores[0] += 0.000000f;
          scores[1] += 0.000000f;
          scores[2] += 1.000000f;
        } else {
          scores[0] += 1.000000f;
          scores[1] += 0.000000f;
          scores[2] += 0.000000f;
        }
      }
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  } else {
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_30(const float f[6], float scores[3]) {
  if (f[2] <= 2084.500000f) { // mq_filtered
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[0] <= 34.350000f) { // temp_c
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_31(const float f[6], float scores[3]) {
  if (f[5] <= 92.173000f) { // thi
    if (f[1] <= 61.449999f) { // humidity_pct
      scores[0] += 0.000000f;
      scores[1] += 1.000000f;
      scores[2] += 0.000000f;
    } else {
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    }
  } else {
    scores[0] += 1.000000f;
    scores[1] += 0.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_32(const float f[6], float scores[3]) {
  if (f[2] <= 2085.500000f) { // mq_filtered
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[5] <= 92.173000f) { // thi
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_33(const float f[6], float scores[3]) {
  if (f[0] <= 34.350000f) { // temp_c
    if (f[4] <= 0.500000f) { // ir_level
      if (f[0] <= 30.550000f) { // temp_c
        scores[0] += 0.000000f;
        scores[1] += 1.000000f;
        scores[2] += 0.000000f;
      } else {
        scores[0] += 0.000000f;
        scores[1] += 0.000000f;
        scores[2] += 1.000000f;
      }
    } else {
      scores[0] += 0.000000f;
      scores[1] += 1.000000f;
      scores[2] += 0.000000f;
    }
  } else {
    scores[0] += 1.000000f;
    scores[1] += 0.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_34(const float f[6], float scores[3]) {
  if (f[2] <= 2085.500000f) { // mq_filtered
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[0] <= 34.350000f) { // temp_c
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_35(const float f[6], float scores[3]) {
  if (f[2] <= 2084.000000f) { // mq_filtered
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[1] <= 95.649998f) { // humidity_pct
      if (f[0] <= 34.350000f) { // temp_c
        scores[0] += 0.000000f;
        scores[1] += 0.000000f;
        scores[2] += 1.000000f;
      } else {
        scores[0] += 1.000000f;
        scores[1] += 0.000000f;
        scores[2] += 0.000000f;
      }
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}
static void eval_tree_36(const float f[6], float scores[3]) {
  if (f[0] <= 34.350000f) { // temp_c
    if (f[5] <= 80.877499f) { // thi
      scores[0] += 0.000000f;
      scores[1] += 1.000000f;
      scores[2] += 0.000000f;
    } else {
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    }
  } else {
    scores[0] += 1.000000f;
    scores[1] += 0.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_37(const float f[6], float scores[3]) {
  if (f[1] <= 61.250000f) { // humidity_pct
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[1] <= 95.149998f) { // humidity_pct
      if (f[0] <= 34.300001f) { // temp_c
        scores[0] += 0.000000f;
        scores[1] += 0.000000f;
        scores[2] += 1.000000f;
      } else {
        scores[0] += 1.000000f;
        scores[1] += 0.000000f;
        scores[2] += 0.000000f;
      }
    } else {
      if (f[0] <= 34.500000f) { // temp_c
        scores[0] += 0.000000f;
        scores[1] += 0.000000f;
        scores[2] += 1.000000f;
      } else {
        scores[0] += 1.000000f;
        scores[1] += 0.000000f;
        scores[2] += 0.000000f;
      }
    }
  }
}
static void eval_tree_38(const float f[6], float scores[3]) {
  if (f[5] <= 92.173000f) { // thi
    if (f[0] <= 30.500000f) { // temp_c
      scores[0] += 0.000000f;
      scores[1] += 1.000000f;
      scores[2] += 0.000000f;
    } else {
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    }
  } else {
    scores[0] += 1.000000f;
    scores[1] += 0.000000f;
    scores[2] += 0.000000f;
  }
}
static void eval_tree_39(const float f[6], float scores[3]) {
  if (f[5] <= 80.877499f) { // thi
    scores[0] += 0.000000f;
    scores[1] += 1.000000f;
    scores[2] += 0.000000f;
  } else {
    if (f[0] <= 34.350000f) { // temp_c
      scores[0] += 0.000000f;
      scores[1] += 0.000000f;
      scores[2] += 1.000000f;
    } else {
      scores[0] += 1.000000f;
      scores[1] += 0.000000f;
      scores[2] += 0.000000f;
    }
  }
}

inline const char* edgePredictClass(
    float temp_c,
    float humidity_pct,
    float mq_filtered,
    int light_raw,
    int ir_level,
    float* out_confidence
) {
  const float thi = 0.8f * temp_c + (humidity_pct / 100.0f) * (temp_c - 14.4f) + 46.4f;
  const float f[6] = {temp_c, humidity_pct, mq_filtered, (float)light_raw, (float)ir_level, thi};
  float scores[3] = {0.0f};
  eval_tree_0(f, scores);
  eval_tree_1(f, scores);
  eval_tree_2(f, scores);
  eval_tree_3(f, scores);
  eval_tree_4(f, scores);
  eval_tree_5(f, scores);
  eval_tree_6(f, scores);
  eval_tree_7(f, scores);
  eval_tree_8(f, scores);
  eval_tree_9(f, scores);
  eval_tree_10(f, scores);
  eval_tree_11(f, scores);
  eval_tree_12(f, scores);
  eval_tree_13(f, scores);
  eval_tree_14(f, scores);
  eval_tree_15(f, scores);
  eval_tree_16(f, scores);
  eval_tree_17(f, scores);
  eval_tree_18(f, scores);
  eval_tree_19(f, scores);
  eval_tree_20(f, scores);
  eval_tree_21(f, scores);
  eval_tree_22(f, scores);
  eval_tree_23(f, scores);
  eval_tree_24(f, scores);
  eval_tree_25(f, scores);
  eval_tree_26(f, scores);
  eval_tree_27(f, scores);
  eval_tree_28(f, scores);
  eval_tree_29(f, scores);
  eval_tree_30(f, scores);
  eval_tree_31(f, scores);
  eval_tree_32(f, scores);
  eval_tree_33(f, scores);
  eval_tree_34(f, scores);
  eval_tree_35(f, scores);
  eval_tree_36(f, scores);
  eval_tree_37(f, scores);
  eval_tree_38(f, scores);
  eval_tree_39(f, scores);

  static const char* kClasses[3] = {"KRITIS", "NORMAL", "WASPADA"};
  int bestIdx = 0;
  float sumScores = 0.0f;
  for (int i = 0; i < 3; i++) {
    sumScores += scores[i];
    if (scores[i] > scores[bestIdx]) bestIdx = i;
  }
  if (out_confidence) {
    *out_confidence = (sumScores > 0.0f) ? (scores[bestIdx] / sumScores) : 0.0f;
  }
  return kClasses[bestIdx];
}
