use std::io;

// 사용자 입력을 받아 공백으로 분리된 숫자를 벡터로 반환하는 도우미 함수
fn get_input() -> Vec<i32> {
    let mut input = String::new();
    io::stdin().read_line(&mut input).expect("입력 실패");
    
    input
        .trim()
        .split_whitespace()
        .map(|x| x.parse().expect("숫자만 입력하세요"))
        .collect()
}

fn main() {
    println!("행렬의 크기를 입력하세요 (행 열): ");
    let dims = get_input();
    let (rows, cols) = (dims[0] as usize, dims[1] as usize);

    // 행렬 초기화 (0으로 채워진 rows x cols 생성)
    // vec![값; 개수] 매크로 사용 [cite: 9155]
    let mut matrix_a = vec![vec![0; cols]; rows];
    let mut matrix_b = vec![vec![0; cols]; rows];
    let mut result = vec![vec![0; cols]; rows];

    println!("첫 번째 행렬의 데이터를 입력하세요:");
    for i in 0..rows {
        println!("{}번째 행의 {}개 숫자 입력:", i + 1, cols);
        let row_data = get_input();
        matrix_a[i] = row_data;
    }

    println!("두 번째 행렬의 데이터를 입력하세요:");
    for i in 0..rows {
        println!("{}번째 행의 {}개 숫자 입력:", i + 1, cols);
        let row_data = get_input();
        matrix_b[i] = row_data;
    }

    // 행렬 덧셈 연산
    for i in 0..rows {
        for j in 0..cols {
            result[i][j] = matrix_a[i][j] + matrix_b[i][j];
        }
    }

    // 결과 출력
    println!("--- 행렬 덧셈 결과 ---");
    for row in &result {
        println!("{:?}", row); // Debug 트레이트 {:?} 사용 [cite: 9130]
    }
}
