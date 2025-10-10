import subprocess
import os
import tensorflow as tf

def summarize_ops(model_path):
    print(f"\n📄 Model: {os.path.basename(model_path)}")

    interpreter = tf.lite.Interpreter(model_path=model_path)
    # ⚠️ Do NOT call allocate_tensors() if the model contains custom ops (e.g., ETHOSU)

    ops = interpreter._get_ops_details()
    op_hist = {}
    for op in ops:
        name = op['op_name']
        op_hist[name] = op_hist.get(name, 0) + 1

    for name, count in sorted(op_hist.items()):
        print(f"    {name}: {count}")

    return op_hist

def compile_with_vela(model_path, output_dir, config="ethos-u55-128"):
    print("\n⚙️ Running Vela...")
    vela_cmd = [
        "vela", model_path,
        "--accelerator-config", config,
        "--output-dir", output_dir,
    ]
    result = subprocess.run(vela_cmd, capture_output=True, text=True)

    if result.returncode != 0:
        print("❌ Vela failed:\n", result.stderr)
        return None

    compiled_path = os.path.join(output_dir, model_path.replace(".tflite", "_vela.tflite"))
    if not os.path.exists(compiled_path):
        # Fallback for unchanged name
        compiled_path = os.path.join(output_dir, os.path.basename(model_path))
    print("✅ Vela output:", os.path.basename(compiled_path))
    return compiled_path

def diff_ops(before, after):
    print("\n📊 Op Comparison:")
    all_ops = sorted(set(before.keys()) | set(after.keys()))
    for op in all_ops:
        b = before.get(op, 0)
        a = after.get(op, 0)
        changed = "✅" if b != a else " "
        print(f"  {changed} {op}: before={b:<2}  after={a:<2}")

if __name__ == "__main__":
    model_path = "mobilenet_v2_1.0_224_INT8.tflite"
    output_dir = "compiled_model"

    print("🔍 BEFORE VELA")
    ops_before = summarize_ops(model_path)

    compiled = compile_with_vela(model_path, output_dir)

    if compiled:
        print("🔍 AFTER VELA")
        ops_after = summarize_ops(compiled)
        diff_ops(ops_before, ops_after)