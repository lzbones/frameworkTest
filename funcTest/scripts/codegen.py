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
    
    for step in data.get('execution_sequence', []):
        node = step['node']
        ctype = step['type']
        cpp_injection.append(f"  // Execution for {node}")
        cpp_injection.append(f"  {ctype}Traits::Input {node}_in;")
        for pin, src in step.get('inputs', {}).items():
            cpp_injection.append(f"  {node}_in.{pin} = {src};")
        cpp_injection.append(f"  {ctype}Traits::Output {node}_out;")
        cpp_injection.append(f"  sub_.{node}.run({node}_in, {node}_out);\n")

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
