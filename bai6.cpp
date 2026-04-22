# Create a PDF exam for Grade 8 Math - Midterm 2 (Chân Trời Sáng Tạo)
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle
from reportlab.lib.styles import getSampleStyleSheet
from reportlab.lib.pagesizes import A4
from reportlab.lib import colors

file_path = "/mnt/data/De_thi_giua_ky_2_Toan_8_CTST.pdf"

doc = SimpleDocTemplate(file_path, pagesize=A4)
styles = getSampleStyleSheet()
content = []

content.append(Paragraph("<b>ĐỀ THI GIỮA KỲ II – TOÁN 8</b>", styles["Title"]))
content.append(Paragraph("Chương trình: Chân Trời Sáng Tạo", styles["Normal"]))
content.append(Paragraph("Thời gian làm bài: 90 phút (không kể thời gian phát đề)", styles["Normal"]))
content.append(Spacer(1, 12))

content.append(Paragraph("<b>PHẦN I. TRẮC NGHIỆM (4 điểm)</b>", styles["Heading2"]))

mcq = [
    "Câu 1. Nghiệm của phương trình 2x + 3 = 7 là: A. x = 1   B. x = 2   C. x = 3   D. x = 4",
    "Câu 2. Hàm số y = 3x là hàm số: A. hằng   B. bậc nhất   C. bậc hai   D. nghịch biến",
    "Câu 3. Với x = -1 thì giá trị của biểu thức 2x² + 1 bằng: A. 1   B. 2   C. 3   D. 4",
    "Câu 4. Phương trình nào sau đây là phương trình bậc nhất một ẩn? A. x²=1  B. 0x+3=0  C. 2x-1=0  D. x²+x=0"
]

for q in mcq:
    content.append(Paragraph(q, styles["Normal"]))
    content.append(Spacer(1, 6))

content.append(Spacer(1, 12))
content.append(Paragraph("<b>PHẦN II. TỰ LUẬN (6 điểm)</b>", styles["Heading2"]))

essay = [
    "Câu 1 (2 điểm). Giải phương trình: a) 3x - 5 = 7   b) 2(x - 1) = x + 3",
    "Câu 2 (2 điểm). Cho biểu thức A = 2x² - 3x + 1. Tính A tại x = 2.",
    "Câu 3 (2 điểm). Một hình chữ nhật có chu vi 36 cm, chiều dài hơn chiều rộng 4 cm. Tính diện tích hình chữ nhật."
]

for q in essay:
    content.append(Paragraph(q, styles["Normal"]))
    content.append(Spacer(1, 12))

doc.build(content)

file_path
