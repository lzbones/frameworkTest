import sys
import json
import os
import re

def generate(json_file):
    with open(json_file, 'r') as f:
        data = json.load(f)

    name = data['name']
    
    # 自动推导代码片段
    cpp_injection = []

    # 1. 自动预声明所有输出载体 (两步遍历解决跨大括号作用域消亡问题)
    def pre_declare(seq):
        for step in seq:
            if step.get('type') == 'IfBlock':
                pre_declare(step.get('then', []))
                pre_declare(step.get('else', []))
            elif step.get('type') == 'ForBlock':
                pre_declare(step.get('body', []))
            elif step.get('node'):
                cpp_injection.append(f"  {step['type']}Traits::Output {step['node']}Out;")
                
    pre_declare(data.get('execution_sequence', []))
    cpp_injection.append("")

    # 2. 递归下降自动推导计算拓扑与控制结构
    def generate_seq(seq, indent="  "):
        for step in seq:
            ctype = step.get('type')
            
            # --- 解析控制流逻辑 ---
            if ctype == "IfBlock":
                cond = step['condition']
                cpp_injection.append(f"{indent}if ({cond}) {{")
                generate_seq(step.get('then', []), indent + "  ")
                if 'else' in step:
                    cpp_injection.append(f"{indent}}} else {{")
                    generate_seq(step.get('else', []), indent + "  ")
                cpp_injection.append(f"{indent}}}\n")
                continue

            if ctype == "ForBlock":
                it = step.get('iterator', 'i')
                start = step.get('start', '0')
                end = step.get('end', '1')
                step_val = step.get('step', '1')
                cpp_injection.append(f"{indent}for (int {it} = {start}; {it} < {end}; {it} += {step_val}) {{")
                generate_seq(step.get('body', []), indent + "  ")
                cpp_injection.append(f"{indent}}}\n")
                continue

            # --- 解析标准计算逻辑 ---
            node = step['node']
            cpp_injection.append(f"{indent}// Execution for {node}")
            cpp_injection.append(f"{indent}{ctype}Traits::Input {node}In;")
            for pin, src in step.get('inputs', {}).items():
                cpp_injection.append(f"{indent}{node}In.{pin} = {src};")
            # 不再声明 {node}Out，前面的预声明已经做过，只执行：
            cpp_injection.append(f"{indent}sub_.{node}.run({node}In, {node}Out);\n")

    generate_seq(data.get('execution_sequence', []))

    cpp_injection.append("  // Output mapping")
    for outPort, src in data.get('outputs', {}).items():
        cpp_injection.append(f"  output.{outPort} = {src};")

    injection_str = "\n".join(cpp_injection)

    # 局部注入修改 CPP 文件
    target_cpp = f"src/{name}.cpp"
    if not os.path.exists(target_cpp):
        print(f"[MBD] WARNING: target cpp {target_cpp} does not exist!")
        return

    with open(target_cpp, 'r') as f:
        content = f.read()

    begin_tag = f"// === MBD_AUTO_GEN_BEGIN [{name}] ==="
    end_tag = f"// === MBD_AUTO_GEN_END [{name}] ==="

    pattern = re.compile(rf"({re.escape(begin_tag)})(.*?)({re.escape(end_tag)})", re.DOTALL)
    
    if pattern.search(content):
        # 执行替换结界内的空间
        new_content = pattern.sub(rf"\1\n{injection_str}\n  \3", content)
        with open(target_cpp, 'w') as f:
            f.write(new_content)
        print(f"[MBD] Code specifically injected into => {target_cpp}")
    else:
        print(f"[MBD] ERROR: Missing injection tags in {target_cpp}")

if __name__ == "__main__":
    for arg in sys.argv[1:]:
        generate(arg)
