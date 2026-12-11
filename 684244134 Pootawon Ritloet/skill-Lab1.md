# Skill-Lab1: ตารางค่าความจริงของตรรกศาสตร์ประพจน์ (Truth Tables) ด้วยภาษา C++

**อ้างอิง:** *Discrete Mathematics and Its Applications*, Kenneth H. Rosen, 8th Edition
**เนื้อหา:** Chapter 1 — The Foundations: Logic and Proofs
(Section 1.1 Propositional Logic และ Section 1.3 Propositional Equivalences)
**ไฟล์โปรแกรม:** `skill_lab1.cpp`

---

## 1. วัตถุประสงค์

1. เข้าใจความหมายของ **ประพจน์ (Proposition)** และ **ตัวเชื่อมเชิงตรรกะ (Logical Connectives)**
2. สร้างตารางค่าความจริงของตัวดำเนินการทุกตัวใน Chapter 1 ด้วย C++
3. ตรวจสอบ **สมมูลเชิงตรรกะ (Logical Equivalence)** ด้วยการเปรียบเทียบตารางค่าความจริง

---

## 2. ทฤษฎีสรุป

**ประพจน์** คือประโยคบอกเล่าที่มีค่าความจริงเป็น *จริง (T)* หรือ *เท็จ (F)* อย่างใดอย่างหนึ่งเท่านั้น
ประพจน์ที่มี n ตัวแปร จะมีตารางค่าความจริงทั้งหมด **2ⁿ แถว**

### 2.1 ตัวดำเนินการใน Section 1.1

| ตัวดำเนินการ | สัญลักษณ์ | อ่านว่า | นิพจน์ C++ |
|---|---|---|---|
| Negation | ¬p | ไม่ใช่ p | `!p` |
| Conjunction | p ∧ q | p และ q | `p && q` |
| Disjunction | p ∨ q | p หรือ q | `p \|\| q` |
| Exclusive Or | p ⊕ q | p หรือ q อย่างใดอย่างหนึ่งเท่านั้น | `p != q` |
| Conditional | p → q | ถ้า p แล้ว q | `!p \|\| q` |
| Biconditional | p ↔ q | p ก็ต่อเมื่อ q | `p == q` |

### 2.2 ตัวดำเนินการเพิ่มเติม (แบบฝึกหัด Section 1.2)

| ตัวดำเนินการ | สัญลักษณ์ | นิพจน์ C++ |
|---|---|---|
| NAND | p \| q | `!(p && q)` |
| NOR | p ↓ q | `!(p \|\| q)` |

---

## 3. ตารางค่าความจริง

### 3.1 Negation (¬p)

| p | ¬p |
|:-:|:-:|
| T | F |
| F | T |

### 3.2 ตารางรวมตัวเชื่อมสองตัวแปร

| p | q | p ∧ q | p ∨ q | p ⊕ q | p → q | p ↔ q | NAND | NOR |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| T | T | T | T | F | T | T | F | F |
| T | F | F | T | T | F | F | T | F |
| F | T | F | T | T | T | F | T | F |
| F | F | F | F | F | T | T | T | T |

### 3.3 Conditional และประพจน์ที่เกี่ยวข้อง (Rosen Sec 1.1)

| p | q | p → q | Converse q → p | Inverse ¬p → ¬q | Contrapositive ¬q → ¬p |
|:-:|:-:|:-:|:-:|:-:|:-:|
| T | T | T | T | T | T |
| T | F | F | T | T | F |
| F | T | T | F | F | T |
| F | F | T | T | T | T |

> p → q **สมมูลกับ Contrapositive** (คอลัมน์ 3 และ 6 เหมือนกันทุกแถว)
> ส่วน Converse และ Inverse **ไม่สมมูล** กับ p → q

### 3.4 ประพจน์เชิงประกอบ 3 ตัวแปร: (p ∨ ¬q) ∧ (q ∨ r)

| p | q | r | p ∨ ¬q | q ∨ r | (p ∨ ¬q) ∧ (q ∨ r) |
|:-:|:-:|:-:|:-:|:-:|:-:|
| T | T | T | T | T | T |
| T | T | F | T | T | T |
| T | F | T | T | T | T |
| T | F | F | T | F | F |
| F | T | T | F | T | F |
| F | T | F | F | T | F |
| F | F | T | T | T | T |
| F | F | F | T | F | F |

---

## 4. โครงสร้างโปรแกรม C++

### 4.1 ฟังก์ชันตัวดำเนินการ

```cpp
bool NOT_(bool p)          { return !p; }          // ¬p
bool AND_(bool p, bool q)  { return p && q; }      // p ∧ q
bool OR_(bool p, bool q)   { return p || q; }      // p ∨ q
bool XOR_(bool p, bool q)  { return p != q; }      // p ⊕ q
bool IMP_(bool p, bool q)  { return !p || q; }     // p → q
bool BIC_(bool p, bool q)  { return p == q; }      // p ↔ q
bool NAND_(bool p, bool q) { return !(p && q); }   // NAND
bool NOR_(bool p, bool q)  { return !(p || q); }   // NOR
```

### 4.2 การสร้างแถวของตาราง

ใช้ลูป `for (int p = 1; p >= 0; --p)` เพื่อให้เรียงลำดับ **T ก่อน F** เหมือนในหนังสือ Rosen

```cpp
for (int p = 1; p >= 0; --p)
    for (int q = 1; q >= 0; --q)
        cout << TF(p) << " " << TF(q) << " " << TF(IMP_(p, q)) << "\n";
```

### 4.3 การตรวจสอบสมมูลเชิงตรรกะ

เปรียบเทียบผลของนิพจน์สองฝั่งทุกแถว ถ้าตรงกันทุกแถวแสดงว่าสมมูลกัน

```cpp
void checkEquivalence(const string& name,
                      function<bool(bool,bool)> L,
                      function<bool(bool,bool)> R) {
    bool same = true;
    for (int p = 0; p <= 1; ++p)
        for (int q = 0; q <= 1; ++q)
            if (L(p, q) != R(p, q)) same = false;
    cout << name << (same ? " : Equivalent" : " : Not equivalent") << "\n";
}
```

---

## 5. วิธีคอมไพล์และรัน

```bash
g++ -std=c++17 skill_lab1.cpp -o skill_lab1
./skill_lab1          # Windows: skill_lab1.exe
```

---

## 6. ผลการตรวจสอบสมมูลเชิงตรรกะ (Section 1.3)

| สมการ | ผลลัพธ์ |
|---|---|
| ¬(p ∧ q) ≡ ¬p ∨ ¬q (De Morgan) | สมมูล |
| ¬(p ∨ q) ≡ ¬p ∧ ¬q (De Morgan) | สมมูล |
| p → q ≡ ¬p ∨ q | สมมูล |
| p → q ≡ ¬q → ¬p (Contrapositive) | สมมูล |
| p ↔ q ≡ (p → q) ∧ (q → p) | สมมูล |
| p → q ≡ q → p (Converse) | **ไม่สมมูล** |

---

## 7. จุดที่ควรจำสำหรับสอบ

| หัวข้อ | สิ่งที่ต้องจำ |
|---|---|
| p → q | เป็นเท็จ **เมื่อ p = T และ q = F เท่านั้น** นอกนั้นเป็นจริงทั้งหมด |
| p ∨ q กับ p ⊕ q | ต่างกันที่แถว T,T โดย OR ได้ T แต่ XOR ได้ F |
| p ↔ q | เป็นจริงเมื่อ p และ q มีค่าความจริง **เหมือนกัน** |
| Contrapositive | สมมูลกับ p → q เสมอ |
| Converse / Inverse | ไม่สมมูลกับ p → q แต่สมมูลกันเอง |
| จำนวนแถว | n ตัวแปร มี 2ⁿ แถว |
| Tautology / Contradiction | ทุกแถวเป็น T / ทุกแถวเป็น F ตามลำดับ |

---

## 8. สรุป

โปรแกรมสามารถแสดงตารางค่าความจริงของตัวเชื่อมทุกตัวใน Rosen Chapter 1 ได้ถูกต้อง
และใช้ตรวจสอบสมมูลเชิงตรรกะได้ด้วยการเปรียบเทียบผลทุกแถว
ซึ่งตรงกับทฤษฎีในหนังสือ
