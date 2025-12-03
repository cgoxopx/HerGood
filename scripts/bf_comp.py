import os
import sys
import random

# 可爱的 BF 指令映射
MAPPING = {
    '>': '好',
    '<': '耶',
    '+': '啊',
    '-': '坏',
    '.': '哦',
    ',': '亲',
    '[': '，',
    ']': '。'
}

# 根据指令不同倾向选用不同模板，感觉会更自然
WORD_BANK = {
    '>': ["向前一步", "继续推进", "再往前看看", "朝未来迈进"],
    '<': ["回想过去", "往回看看", "退一步思考", "倒退一步"],
    '+': ["充满力量", "变得更强", "提升一下", "增加能量"],
    '-': ["冷静下来", "削弱一点", "安静片刻", "减少负担"],
    '.': ["说了声", "轻轻表达", "跺jiojio", "吐露心声"],
    ',': ["接受了", "悄然收下", "听到了", "默默接收"],
    '[': ["开始思考", "掀开序幕", "准备循环", "进入阶段"],
    ']': ["结束思考", "画上句点", "完成阶段", "退出循环"]
}

# 用于随机插入的杂句（狗屁不通式）
FILLERS = [
    "事实上", "说真的", "有时候", "令人震惊的是",
    "根据不可靠统计", "从理论上讲", "当然",
    "毫无疑问", "在某种程度上", "归根结底"
]

def decorate_instruction(inst_char):
    """生成一段带注释的自然语言 + 可爱指令"""
    cute_inst = MAPPING.get(inst_char, '')

    # 随机从对应指令词库选词
    keyword = random.choice(WORD_BANK.get(inst_char, ["然后"]))

    # 插入 filler
    if random.random() < 0.4:
        filler = random.choice(FILLERS)
        text = f"{filler},{keyword}{cute_inst}"
    else:
        text = f"{keyword}{cute_inst}"

    return text

def standard_to_cute_with_sentences(code, avg_sentence_len=6):
    """将 BF 代码转换成带句子结构的伪自然语言，同时保留可执行性"""
    parts = []
    current_sentence = []

    last_code = None
    for c in code:
        if c in MAPPING:
            # print(c)
            if last_code != c:
                decorated = decorate_instruction(c)
                current_sentence.append(decorated)

                # 控制句子长度（随机浮动）
                if len(current_sentence) >= random.randint(avg_sentence_len-2, avg_sentence_len+2):
                    parts.append("".join(current_sentence))
                    current_sentence = []
            else:
                # 重复指令，不重复装饰
                current_sentence.append(MAPPING[c])
            last_code = c
        else:
            # 其他字符忽略（注释）
            continue

    # 最后一行句子
    if current_sentence:
        parts.append("".join(current_sentence) + ".")

    return "\n".join(parts)


if __name__ == '__main__':
    if len(sys.argv) != 2:
        print("Usage: python bf_comp.py <filename>")
        sys.exit(1)

    filename = sys.argv[1]
    with open(filename, 'r', encoding="utf-8") as f:
        code = f.read()

    cute_text = standard_to_cute_with_sentences(code)
    print(cute_text)
