use std::collections::HashMap;
use std::io;

fn main() {
    // HashMap 생성: <이름(String), 전화번호(String)> 저장
    let mut phonebook: HashMap<String, String> = HashMap::new();

    loop {
        println!("\n=== 전화번호부 메뉴 ===");
        println!("1. 추가  2. 검색  3. 전체목록  4. 종료");
        println!("선택>> ");

        let mut choice = String::new();
        io::stdin().read_line(&mut choice).expect("입력 에러");
        
        match choice.trim() {
            "1" => {
                println!("이름 입력:");
                let mut name = String::new();
                io::stdin().read_line(&mut name).expect("입력 에러");
                
                println!("번호 입력:");
                let mut number = String::new();
                io::stdin().read_line(&mut number).expect("입력 에러");

                // insert: 맵에 데이터 저장 (이미 있는 키면 덮어씀)
                phonebook.insert(name.trim().to_string(), number.trim().to_string());
                println!("저장되었습니다.");
            },
            "2" => {
                println!("검색할 이름 입력:");
                let mut search_name = String::new();
                io::stdin().read_line(&mut search_name).expect("입력 에러");
                let key = search_name.trim();

                // get: 키로 값을 조회. 결과는 Option<&String> 타입 (Some 또는 None)
                match phonebook.get(key) {
                    Some(number) => println!("{}의 번호: {}", key, number),
                    None => println!("'{}'을(를) 찾을 수 없습니다.", key),
                }
            },
            "3" => {
                println!("--- 저장된 목록 ({}) ---", phonebook.len());
                // 맵의 모든 키-값 쌍을 순회
                for (name, number) in &phonebook {
                    println!("{}: {}", name, number);
                }
            },
            "4" => {
                println!("프로그램을 종료합니다.");
                break;
            },
            _ => println!("잘못된 선택입니다. 다시 입력해주세요."),
        }
    }
}
